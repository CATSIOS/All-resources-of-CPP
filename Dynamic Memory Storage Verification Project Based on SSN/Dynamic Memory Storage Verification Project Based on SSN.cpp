#include <Windows.h>
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <chrono>
#include <cmath>
#include <deque>
#include <algorithm>
#include <random>
#include <unordered_set>

using namespace std;

// ===================== 12万神经元核心参数 =====================
const unsigned MAX_Neuron = 120000;           // 12万神经元
const double LEARNING_RATE = 0.018;
const double FORGETTING_BASE = 0.9985;
const double EPS = 1e-6;
const unsigned SEQ_MEM_LENGTH = 20;

const double LOCAL_RADIUS = 28.0;
const double SYNAPSE_DENSITY = 0.92;         // 连接密度

const double ASYNC_UPDATE_RATIO = 0.25;      // 异步更新比例

const double RESTING_POTENTIAL = 0.0;
const double FIRING_THRESHOLD = 0.28;
const double NORMAL_LEAK = 0.96;
const double FACILITATED_LEAK = 0.985;        // 易化窗口漏电
const double RESET_POTENTIAL = 0.0;

const double LAYER_RATIO[3] = { 0.2, 0.3, 0.5 };
vector<unsigned> layer_boundary;

const int INHIBITORY_PERCENT[3] = { 12, 22, 24 };

// 易化窗口参数
const int FACILITATION_DURATION = 4;
const double FACILITATED_THRESHOLD = 0.12;
const double FACILITATED_PUSH = 0.06;

// 记忆固化检测参数
const vector<unsigned> MEMORY_ENGRAM = { 7891, 1093, 3420, 5964, 5366, 11009, 20533 }; // 您的固定记忆链
const int CHECK_WINDOW = 30;
const int MAX_GAP = 5;
const int CONSECUTIVE_MATCH = 3;
// ===============================================================

struct Vec3 { double x, y, z; };

struct Connection {
    unsigned target;
    int delay;
    double weight;
    int silence_counter = 0;
};

vector<vector<Connection>> connectome;

vector<double> NeuronBufA;
vector<double> NeuronBufB;
vector<double>* readable = &NeuronBufA;

struct PendingSignal {
    unsigned target;
    double value;
    int arrival_step;
};
deque<PendingSignal> pending_signals;
mutex pending_mutex;

vector<Vec3> NeuronPos;
vector<int> neuron_layer;
vector<bool> is_inhibitory;
vector<int> last_spike_step;
vector<int> abs_refractory;
vector<int> rel_refractory;
vector<double> dynamic_threshold;
vector<double> dopamine;

vector<int> facilitation_left;
vector<unsigned> facilitated_neurons;

thread_local mt19937_64 rng(random_device{}());
mutex brain_mutex;
deque<unsigned> spike_sequence;
unsigned global_step = 0;

// ------------------ 工具函数 ------------------
double distance(const Vec3& a, const Vec3& b) {
    double dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    double d = sqrt(dx * dx + dy * dy + dz * dz);
    return max(d, 0.001);
}

bool poisson_spike() {
    uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng) < ASYNC_UPDATE_RATIO;
}

void setLayerBoundary() {
    layer_boundary.resize(4);
    layer_boundary[0] = 0;
    layer_boundary[1] = (unsigned)(MAX_Neuron * LAYER_RATIO[0]);
    layer_boundary[2] = layer_boundary[1] + (unsigned)(MAX_Neuron * LAYER_RATIO[1]);
    layer_boundary[3] = MAX_Neuron;
}

// ------------------ 构建连接 ------------------
void buildConnectome(unsigned detectID) {
    connectome.resize(MAX_Neuron);
    uniform_int_distribution<unsigned> n_dist(0, MAX_Neuron - 1);
    int baseLocal = (int)(48 * SYNAPSE_DENSITY);
    int baseRemote = (int)(4 * SYNAPSE_DENSITY);

    for (unsigned i = 0; i < MAX_Neuron; ++i) {
        int built = 0, attempts = 0;
        while (built < baseLocal && attempts < 1000) {
            unsigned j = n_dist(rng);
            bool same_layer = (neuron_layer[i] == neuron_layer[j]);
            if (i == j || !same_layer) { ++attempts; continue; }
            double d = distance(NeuronPos[i], NeuronPos[j]);
            if (d > LOCAL_RADIUS) { ++attempts; continue; }

            bool exist = false;
            for (auto& c : connectome[i]) if (c.target == j) { exist = true; break; }
            if (!exist) {
                int del = same_layer ? 1 : 2 + (rng() % 2);
                connectome[i].push_back({ j, del, 1.2 / d, 0 });
                ++built;
            }
            ++attempts;
        }

        for (int k = 0; k < baseRemote; ++k) {
            unsigned j = n_dist(rng);
            if (j == i || neuron_layer[i] == neuron_layer[j]) continue;
            bool exist = false;
            for (auto& c : connectome[i]) if (c.target == j) { exist = true; break; }
            if (!exist) {
                double d = distance(NeuronPos[i], NeuronPos[j]);
                connectome[i].push_back({ j, 3, 0.8 / d, 0 });
            }
        }
    }

    // 预固化线索神经元及其近邻的强连接
    for (unsigned i = (detectID >= 6 ? detectID - 6 : 0);
        i <= min(detectID + 6, MAX_Neuron - 1); ++i) {
        for (auto& c : connectome[i]) {
            if (c.weight > 0) c.weight = 2.2;
        }
    }

    // 抑制性神经元权重置负
    for (unsigned i = 0; i < MAX_Neuron; ++i) {
        if (is_inhibitory[i]) {
            for (auto& c : connectome[i]) c.weight = -fabs(c.weight) * 0.9;
        }
    }
}

// ------------------ 初始化大脑 ------------------
void initBrain(unsigned detectID) {
    setLayerBoundary();
    NeuronPos.resize(MAX_Neuron);
    neuron_layer.resize(MAX_Neuron);
    is_inhibitory.resize(MAX_Neuron);
    last_spike_step.assign(MAX_Neuron, -999);
    abs_refractory.resize(MAX_Neuron);
    rel_refractory.resize(MAX_Neuron);
    dynamic_threshold.assign(MAX_Neuron, FIRING_THRESHOLD);
    facilitation_left.assign(MAX_Neuron, 0);
    dopamine.assign(MAX_Neuron, 0.0);

    uniform_int_distribution<int> abs_dist(1, 2);
    uniform_int_distribution<int> rel_dist(2, 4);
    uniform_real_distribution<double> pos_dist(-25, 25);

    for (unsigned i = 0; i < MAX_Neuron; ++i) {
        neuron_layer[i] = (i < layer_boundary[1]) ? 0 : (i < layer_boundary[2] ? 1 : 2);
        double base = neuron_layer[i] * 32.0;
        NeuronPos[i] = { pos_dist(rng) + base, pos_dist(rng), pos_dist(rng) };
        abs_refractory[i] = abs_dist(rng);
        rel_refractory[i] = rel_dist(rng);

        int p = INHIBITORY_PERCENT[neuron_layer[i]];
        is_inhibitory[i] = (uniform_int_distribution<int>(0, 99)(rng) < p);
    }

    is_inhibitory[detectID] = false;
    buildConnectome(detectID);
}

// ------------------ STDP 与记忆 ------------------
void stdpLearn() {
    if (spike_sequence.size() < 2) return;
    const vector<int> window = { 2, 4, 6 };
    const double A_PLUS = 0.022, A_MINUS = 0.018;

    for (size_t i = 0; i < spike_sequence.size(); ++i) {
        unsigned pre = spike_sequence[i];
        int max_win = window[neuron_layer[pre]];
        for (size_t j = i + 1; j < spike_sequence.size() && (j - i) <= max_win; ++j) {
            unsigned post = spike_sequence[j];
            double dt = (double)(j - i);

            for (auto& c : connectome[pre]) {
                if (c.target == post) {
                    c.weight += A_PLUS * exp(-dt / 2.0) * (1 + dopamine[pre] * 0.3);
                    c.weight = clamp(c.weight, -10.0, 10.0);
                    c.silence_counter = 0;
                }
            }
            for (auto& c : connectome[post]) {
                if (c.target == pre) {
                    c.weight -= A_MINUS * exp(-dt / 2.0);
                    c.weight = clamp(c.weight, -10.0, 10.0);
                    c.silence_counter = 0;
                }
            }
        }
    }
}

void globalForget() {
    for (auto& syns : connectome) {
        for (auto& c : syns) {
            if (fabs(c.weight) < 1.5) {
                c.silence_counter = min(c.silence_counter + 1, 55);
                double rate = max(FORGETTING_BASE - 0.001 * c.silence_counter, 0.94);
                c.weight *= rate;
            }
        }
    }
}

void synapticConsolidation() {
    for (auto& syns : connectome) {
        for (auto& c : syns) {
            if (fabs(c.weight) > 2.5) c.weight *= 1.00002;
        }
    }
}

// ------------------ 信号传递 ------------------
void sendToTarget(unsigned from, unsigned to, double val) {
    int delay = 1;
    for (auto& c : connectome[from]) if (c.target == to) { delay = c.delay; break; }
    lock_guard<mutex> lk(pending_mutex);
    pending_signals.push_back({ to, val, (int)global_step + delay });
    while (pending_signals.size() > 12000) pending_signals.pop_front();
}

void Transmit(unsigned ID, const vector<double>& src, vector<double>& target) {
    double mp = src[ID];
    int step_diff = global_step - last_spike_step[ID];

    if (step_diff < abs_refractory[ID]) {
        target[ID] = RESTING_POTENTIAL;
        return;
    }

    bool facilitated = (facilitation_left[ID] > 0);
    double thresh = facilitated ? FACILITATED_THRESHOLD : dynamic_threshold[ID];
    double leak = facilitated ? FACILITATED_LEAK : NORMAL_LEAK;

    if (step_diff < abs_refractory[ID] + rel_refractory[ID]) thresh *= 1.8;
    dynamic_threshold[ID] += (FIRING_THRESHOLD - dynamic_threshold[ID]) * 0.08;

    if (neuron_layer[ID] == 2) leak += 0.01;
    mp *= leak;
    mp = clamp(mp, RESTING_POTENTIAL, 2.2 * FIRING_THRESHOLD);

    if (mp >= thresh) {
        last_spike_step[ID] = global_step;
        dynamic_threshold[ID] = FIRING_THRESHOLD * 1.6;
        dopamine[ID] = min(dopamine[ID] + 0.15, 1.0);

        if (spike_sequence.size() >= SEQ_MEM_LENGTH) spike_sequence.pop_front();
        spike_sequence.push_back(ID);

        target[ID] = RESET_POTENTIAL;

        double w_sum = 0;
        for (auto& c : connectome[ID]) w_sum += fabs(c.weight);
        if (w_sum < EPS) return;

        for (auto& c : connectome[ID]) {
            double v = mp * c.weight / w_sum;
            sendToTarget(ID, c.target, v);
        }
    }
    else {
        target[ID] = mp;
        dopamine[ID] = max(dopamine[ID] - 0.005, 0.0);
    }

    if (facilitated) {
        facilitation_left[ID]--;
    }
}

void processPendingSignals(vector<double>& target) {
    lock_guard<mutex> lk(pending_mutex);
    while (!pending_signals.empty() && pending_signals.front().arrival_step <= (int)global_step) {
        auto ps = pending_signals.front();
        pending_signals.pop_front();
        target[ps.target] += ps.value;
    }
}

// ------------------ 全脑更新 ------------------
void all_transmit() {
    lock_guard<mutex> lk(brain_mutex);
    vector<double>& src = *readable;
    vector<double>& tar = (readable == &NeuronBufA) ? NeuronBufB : NeuronBufA;

    const vector<double> base_noise = { 0.055, 0.035, 0.025 };
    uniform_real_distribution<double> noise(0, 0.035);

    for (unsigned i = 0; i < MAX_Neuron; ++i) {
        double n = noise(rng) * 0.12 + base_noise[neuron_layer[i]];
        double leak = (facilitation_left[i] > 0) ? FACILITATED_LEAK : NORMAL_LEAK;
        src[i] = src[i] * leak + n;
        src[i] = clamp(src[i], RESTING_POTENTIAL, 2.2 * FIRING_THRESHOLD);
    }

    for (unsigned id : facilitated_neurons) {
        if (facilitation_left[id] > 0) {
            src[id] += FACILITATED_PUSH * FIRING_THRESHOLD;
        }
    }

    processPendingSignals(src);

    vector<unsigned> active;
    active.reserve((size_t)(MAX_Neuron * ASYNC_UPDATE_RATIO));
    for (unsigned i = 0; i < MAX_Neuron; ++i) {
        if (src[i] > RESTING_POTENTIAL + 1e-6 && poisson_spike())
            active.push_back(i);
    }

    tar = src;
    for (unsigned i : active) Transmit(i, src, tar);

    stdpLearn();
    if (global_step % 10 == 0) globalForget();
    if (global_step % 25 == 0) synapticConsolidation();

    readable = (readable == &NeuronBufA) ? &NeuronBufB : &NeuronBufA;
    global_step++;
}

void run() {
    while (true) {
        all_transmit();
        this_thread::sleep_for(chrono::microseconds(180));
    }
}

// ------------------ 记忆检索 ------------------
void patternRetrieveAndReactivate(unsigned clue_id) {
    vector<double>& curr = *readable;
    facilitated_neurons.clear();

    curr[clue_id] += FIRING_THRESHOLD * 2.2;
    facilitation_left[clue_id] = FACILITATION_DURATION;
    facilitated_neurons.push_back(clue_id);

    vector<pair<unsigned, double>> neighbors;
    for (auto& c : connectome[clue_id]) {
        if (c.weight > 0.1) neighbors.emplace_back(c.target, c.weight);
    }
    sort(neighbors.begin(), neighbors.end(), [](auto& a, auto& b) {return a.second > b.second; });

    cout << "\n【海马体回忆】激活线索 " << clue_id << " 记忆链：";
    int cnt = 0;
    for (auto& [id, w] : neighbors) {
        if (cnt++ >= 6) break;
        curr[id] += FIRING_THRESHOLD * 0.8;
        facilitation_left[id] = FACILITATION_DURATION;
        facilitated_neurons.push_back(id);
        cout << id << " ";
    }
    cout << "\n记忆回路已激活！\n";
}

// ------------------ 严谨固化检测 ------------------
bool containsEngram(const deque<unsigned>& seq, const vector<unsigned>& engram) {
    if (seq.size() < engram.size()) return false;
    for (size_t i = 0; i <= seq.size() - engram.size(); ++i) {
        size_t k = 0, pos = i;
        while (k < engram.size() && pos < seq.size()) {
            if (seq[pos] == engram[k]) ++k;
            ++pos;
            if (pos - i - k > (size_t)MAX_GAP) break;
        }
        if (k == engram.size()) return true;
    }
    return false;
}

void replaySequence(unsigned highlightID) {
    lock_guard<mutex> lk(brain_mutex);
    cout << "\n【海马体尖波涟漪·记忆回放】";
    for (unsigned id : spike_sequence) cout << id << " → ";
    cout << "END\n";

    deque<unsigned> recent_seq;
    if (spike_sequence.size() > CHECK_WINDOW) {
        auto it = spike_sequence.end() - CHECK_WINDOW;
        recent_seq.assign(it, spike_sequence.end());
    }
    else {
        recent_seq = spike_sequence;
    }

    bool engram_found = containsEngram(recent_seq, MEMORY_ENGRAM);
    static int consecutive_match = 0;
    if (engram_found) consecutive_match++;
    else consecutive_match = 0;

    cout << "状态：";
    if (consecutive_match >= CONSECUTIVE_MATCH) {
        cout << " 记忆因果链稳定复现（固化成功）";
    }
    else if (engram_found) {
        cout << " 检测到记忆链，稳固中... (" << consecutive_match << "/" << CONSECUTIVE_MATCH << ")";
    }
    else {
        cout << " 学习中... (无完整链)";
    }
    cout << endl;
}

// ===================== 主函数 =====================
int main() {
    cout << "初始神经元ID (0~119999): ";
    unsigned detectID; cin >> detectID;
    cout << "初始激活强度 (推荐5~10): ";
    double init_val; cin >> init_val;

    initBrain(detectID);
    NeuronBufA.assign(MAX_Neuron, RESTING_POTENTIAL);
    NeuronBufB.assign(MAX_Neuron, RESTING_POTENTIAL);

    for (unsigned i = (detectID >= 10 ? detectID - 10 : 0);
        i <= min(detectID + 10, MAX_Neuron - 1); ++i) {
        NeuronBufA[i] = init_val * (1.0 - 0.07 * abs((int)(i - detectID)));
    }
    readable = &NeuronBufA;

    thread brain(run);
    brain.detach();

    cout << "\n大脑启动成功！快捷键：\n";
    cout << "1 = 随机刺激 | 2 = 线索回忆 | 3 = 记忆回放(含固化检测) | Q = 退出\n\n";

    int step = 0;
    bool k1 = 0, k2 = 0, k3 = 0;
    while (true) {
        this_thread::sleep_for(chrono::milliseconds(5));
        step++;

        if (step % 20 == 0) {
            lock_guard<mutex> lk(brain_mutex);
            double val = (*readable)[detectID];
            bool spiking = (last_spike_step[detectID] == global_step - 1);
            cout << "[Step " << step << "] 神经元" << detectID
                << " 电位:" << val << (spiking ? " 放电" : " 待机") << "        \r";
        }

        if (GetAsyncKeyState('1') & 0x8000 && !k1) {
            k1 = 1;
            lock_guard<mutex> lk(brain_mutex);
            unsigned id = layer_boundary[0] + (rng() % (layer_boundary[1] - layer_boundary[0]));
            (*readable)[id] += 4.5;
            cout << "\n🟦 外部刺激：感知神经元 " << id << " 激活\n";
        }
        else if (!(GetAsyncKeyState('1') & 0x8000)) k1 = 0;

        if (GetAsyncKeyState('2') & 0x8000 && !k2) {
            k2 = 1;
            lock_guard<mutex> lk(brain_mutex);
            patternRetrieveAndReactivate(detectID);
        }
        else if (!(GetAsyncKeyState('2') & 0x8000)) k2 = 0;

        if (GetAsyncKeyState('3') & 0x8000 && !k3) {
            k3 = 1;
            replaySequence(detectID);
        }
        else if (!(GetAsyncKeyState('3') & 0x8000)) k3 = 0;

        if (GetAsyncKeyState('Q') & 0x8000) {
            cout << "\n 大脑系统关闭\n";
            exit(0);
        }
    }
    return 0;
}