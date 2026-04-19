#include <iostream>
#include <set>
#include <mutex>
#include <fstream>
#include <sstream>
#include <App.h>

struct UserData {};

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) return "";
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main() {
    std::mutex mtx;
    std::set<uWS::WebSocket<false, true, UserData>*> clients;

    uWS::App()
        .get("/", [](auto* res, auto* req) {
        std::string html = readFile("chat.html");
        if (!html.empty()) {
            res->writeHeader("Content-Type", "text/html; charset=utf-8")->end(html);
        }
        else {
            res->writeStatus("404 Not Found")->end("chat.html not found");
        }
            })
        .ws<UserData>("/", {
            .open = [&](auto* ws) {
                std::lock_guard<std::mutex> lock(mtx);
                clients.insert(ws);
                std::cout << "[OPEN] Client connected. Total: " << clients.size() << std::endl;
            },
            .message = [&](auto* ws, std::string_view message, uWS::OpCode opCode) {
                std::lock_guard<std::mutex> lock(mtx);
                int count = 0;
                for (auto* client : clients) {
                    if (client != ws) {
                        client->send(message, opCode);
                        count++;
                    }
                }
                std::cout << "[MSG] Broadcasted to " << count << " others." << std::endl;
            },
            .close = [&](auto* ws, int /*code*/, std::string_view /*message*/) {
                std::lock_guard<std::mutex> lock(mtx);
                clients.erase(ws);
                std::cout << "[CLOSE] Remaining: " << clients.size() << std::endl;
            }
            })
        .listen(8080, [](auto* token) {
        if (token) {
            std::cout << "Server running on http://localhost:8080" << std::endl;
        }
        else {
            std::cout << "Failed to listen on port 8080." << std::endl;
        }
            })
        .run();

    return 0;
}