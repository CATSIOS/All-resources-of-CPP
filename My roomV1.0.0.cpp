//-1:man	0：空气	1：墙	2：门	3：桌	4：壁	5：炉 	6：床 


//level的详细说明
//0：经历了myroom	1：经历了yard	2：经历了market 	3：得到了——信-1—— 	4：经历了 blacksmith_Workshop	5：和blacksmith_Workshop的人对话	6:经历bird_home		7:成功递交信件给bird	8：到达outside		9：和outside里的人对话并拿到纸条 
//10: 经历了TT_home 11:得到了——钥匙-1—— 	12:在tube_4中与人对话	13：经历tube5	14：经历another_country 	15：经历another_country_Buruen_home
//16：在another_country_Buruen_home和Buruen对话		17:经历another_country_supermarket		18:获得--翻译器--
//19:经历thinking	20:
#include <bits/stdc++.h>
#include <windows.h>
#include<conio.h>
using namespace std;
//变量定义区 
int player_x=2;//玩家x坐标
int player_y=2;//玩家y坐标



int Last_player_x=1;
int Last_player_y=1;
const int how_long=20;//定义有多少个文本

string identifier[how_long]={"  ","墙","门","桌","壁","炉","床","厕","花","窗","  ","人","铁","砧","猫","鸟","闩","纸"};

string now_MAP;//存储当前地图名称
string bag[10000];//背包

int now_level=0;

bool can_interaction[how_long]={0,0,1,0,0,0,1,1,1,0,0,1,0,0,1,1,1,1};

//定义地图11*13
//-1:man	0：空气	1：墙	2：门	3：桌	4：壁	5：炉 	6：床	7:厕	8：花	9：窗	10:空气墙 	11:人 	12.铁 	13.砧 	14. 猫 15.鸟	16.闩 	17.纸（结局） 
int MAP_myroom[30][30]{
	{1 ,1 ,1 ,1 ,4 ,5 ,1 ,1 ,1 ,1 ,1 ,1 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,6 ,6 ,14,0 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,6 ,6 ,6 ,0 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 1},
	{1 ,3 ,3 ,3 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 1},
	{1 ,3 ,3 ,3 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,7 , 1},
	{1 ,0 ,0 ,0 ,1 ,1 ,1 ,1 ,2 ,2 ,1 ,1 , 1},
	{1 ,0 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,8 ,0 ,8 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,1 ,9 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
};

int MAP_yard[30][30]{
	{1,2,2,1,0,0,0,0,0,0,0,0,0},
	{1,0,0,1,0,0,0,0,0,0,0,0,0},
	{1,0,0,1,0,0,0,0,0,0,0,0,0},
	{1,0,0,1,0,1,1,0,0,0,0,0,0},
	{1,0,0,1,1,8,8,1,1,1,1,1,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,8,0,0,0,0,0,1},
	{1,0,8,0,8,0,0,0,0,0,0,0,1},
	{1,0,0,8,0,0,0,0,1,0,1,0,1},
	{1,0,0,0,0,0,0,0,1,0,1,0,1},
	{1,1,1,1,1,1,1,1,1,2,1,1,1},
};
int MAP_market[30][30]{
	{1 ,10,10,10,10,10,10,10,10,1 ,1 ,1 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,4 ,5 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,0 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,9 ,0 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 1},
	{2 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,9 ,8 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,9 ,8 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,0 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,3 ,0 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,3 ,11, 1},
	{1 ,10,10,10,10,10,10,10,10,1 ,1 ,1 , 1},
};
int MAP_blacksmith_Workshop[30][30]{
	{1 ,2 ,2 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1},
	{1 ,0 ,0 ,8 ,1 ,0 ,4 ,5 ,0 ,0 ,11,0 , 1},
	{1 ,0 ,0 ,0 ,9 ,0 ,0 ,0 ,0 ,12,13,0 , 1},
	{1 ,0 ,0 ,0 ,9 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 1},
	{1 ,0 ,0 ,0 ,1 ,1 ,1 ,3 ,3 ,0 ,0 ,0 , 1},
	{1 ,8 ,0 ,0 ,0 ,0 ,1 ,3 ,3 ,0 ,0 ,0 , 1},
	{1 ,1 ,8 ,0 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,1 , 1},
	{0 ,1 ,0 ,0 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,1 , 0},
	{0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 , 0},
	{0 ,1 ,1 ,1 ,1 ,0 ,0 ,0 ,1 ,1 ,1 ,1 , 0},
	{0 ,0 ,0 ,0 ,1 ,1 ,1 ,1 ,1 ,0 ,0 ,0 , 0},
};
int MAP_BIRD_home[30][30]{
	{1 ,2 ,2 ,1 ,1 ,1 ,1 ,9 ,9 ,9 ,1 ,9 ,1 },
	{1 ,0 ,0 ,1 ,0 ,0 ,1 ,3 ,3 ,3 ,9 ,15,1 },
	{1 ,0 ,0 ,1 ,0 ,0 ,1 ,0 ,0 ,0 ,9 ,0 ,1 },
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,0 ,9 },
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,15,0 ,0 ,0 ,0 ,1 },
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 },
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,8 },
	{1 ,0 ,1 ,1 ,6 ,6 ,0 ,0 ,0 ,0 ,1 ,0 ,1 },
	{1 ,0 ,1 ,1 ,6 ,6 ,0 ,0 ,0 ,0 ,9 ,0 ,1 },
	{1 ,0 ,7 ,1 ,6 ,6 ,4 ,5 ,0 ,11,9 ,0 ,8 },
	{1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 ,1 },
};
int MAP_outside[30][30]{
	{10,10,2 ,10,10,10,10,10,10,10,10,10,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,8 ,0 ,8 ,10},
	{10,0 ,0 ,14,0 ,0 ,0 ,8 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,8 ,0 ,0 ,0 ,15,0 ,0 ,10},
	{8 ,0 ,0 ,0 ,0 ,0 ,8 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,14,0 ,0 ,0 ,0 ,0 ,11,8 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,8 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,10,10,8 ,10,8 ,10,10,10,10,10,10,10},
};
int MAP_TT_home[30][30]{
	{1 ,2 ,2 ,1 ,1 ,1 ,9 ,9 ,1 ,9 ,9 ,1 ,10},
	{1 ,0 ,0 ,1 ,0 ,6 ,6 ,6 ,1 ,3 ,3 ,1 ,10},
	{1 ,0 ,0 ,0 ,0 ,6 ,6 ,6 ,1 ,11,0 ,1 ,10},
	{1 ,0 ,0 ,1 ,1 ,1 ,1 ,1 ,0 ,0 ,0 ,1 ,10},
	{1 ,0 ,0 ,0 ,0 ,4 ,5 ,0 ,0 ,0 ,0 ,9 ,10},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,9 ,10},
	{1 ,0 ,0 ,0 ,0 ,3 ,3 ,0 ,0 ,1 ,0 ,1 ,10},
	{1 ,0 ,0 ,0 ,3 ,3 ,3 ,3 ,0 ,1 ,0 ,1 ,10},
	{1 ,0 ,0 ,0 ,0 ,3 ,3 ,0 ,0 ,1 ,0 ,1 ,10},
	{1 ,0 ,1 ,1 ,0 ,1 ,0 ,1 ,0 ,1 ,7 ,1 ,10},
	{1 ,1 ,0 ,0 ,1 ,0 ,1 ,0 ,1 ,0 ,1 ,0 ,10},
};
int MAP_tube_1[30][30]{
	{1 ,2 ,1 ,10,10,10,10,10,10,0 ,0 ,0 , 0},
	{1 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,10,10,0 , 0},
	{1 ,0 ,0 ,1 ,0 ,10,10,10,0 ,0 ,11,0 , 0},
	{1 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,10,10,10,10, 0},
	{1 ,0 ,1 ,1 ,1 ,1 ,1 ,0 ,0 ,10,0 ,10, 0},
	{1 ,0 ,0 ,0 ,0 ,14,1 ,10,0 ,0 ,0 ,10, 0},
	{1 ,0 ,1 ,1 ,1 ,1 ,1 ,10,10,10,0 ,10, 0},
	{1 ,0 ,1 ,10,10,10,10,10,0 ,10,0 ,10, 0},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10, 0},
	{1 ,0 ,1 ,10,10,10,10,10,10,10,10,10, 0},
	{1 ,2 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
};

int MAP_tube_2[30][30]{
	{1 ,2 ,2 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,1 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,15,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,1 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{1 ,2 ,2 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
};
int MAP_tube_3[30][30]{
	{1 ,2 ,2 ,1 ,10,10,10,10,10,10,10,10,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,14,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,2 ,2 ,1 ,10,10,10,10,10,10,10,10,10},
};
int MAP_tube_4[30][30]{
	{1 ,2 ,2 ,1 ,10,10,10,10,10,10,10,10,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,11,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,2 ,2 ,1 ,10,10,10,10,10,10,10,10,10},
};
int MAP_tube_5[30][30]{
	{1 ,2 ,2 ,1 ,10,10,10,10,10,10,10,10,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,-1,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{1 ,2 ,2 ,1 ,10,10,10,10,10,10,10,10,10},
};
int MAP_another_country[30][30]{
	{1 ,2 ,2 ,1 ,10,10,1 ,1 ,1 ,1 ,1 ,1 , 1},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 1},
	{10,0 ,0 ,0 ,0 ,0 ,1 ,1 ,1 ,0 ,0 ,0 , 1},
	{10,0 ,0 ,0 ,0 ,11,0 ,1 ,0 ,0 ,0 ,4 , 1},
	{10,0 ,0 ,0 ,11,0 ,0 ,1 ,8 ,0 ,0 ,5 , 1},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,9 ,3 ,0 ,11,0 , 1},
	{10,0 ,11,0 ,0 ,0 ,11,9 ,3 ,0 ,0 ,0 , 1},
	{10,0 ,11,0 ,11,0 ,0 ,9 ,3 ,0 ,0 ,0 , 1},
	{10,0 ,0 ,0 ,0 ,0 ,1 ,0 ,0 ,0 ,0 ,0 , 1},
	{10,11,0 ,0 ,0 ,11,1 ,0 ,0 ,0 ,0 ,0 , 1},
	{10,10,10,10,10,10,1 ,2 ,2 ,1 ,1 ,1 , 1},
};
int MAP_another_country_Buruen_home[30][30]{
	{1 ,2 ,2 ,1 ,1 ,9 ,9 ,9 ,9 ,1 ,1 ,1 , 0},
	{1 ,0 ,0 ,1 ,0 ,0 ,11,0 ,0 ,0 ,4 ,5 , 1},
	{1 ,0 ,0 ,1 ,0 ,3 ,3 ,3 ,3 ,0 ,0 ,0 , 1},
	{1 ,0 ,0 ,1 ,0 ,3 ,3 ,3 ,3 ,1 ,1 ,1 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,8 ,10},
	{1 ,1 ,0 ,0 ,0 ,1 ,1 ,1 ,1 ,9 ,0 ,8 ,10},
	{0 ,0 ,1 ,0 ,0 ,1 ,6 ,6 ,6 ,9 ,0 ,8 ,10},
	{0 ,0 ,1 ,1 ,0 ,0 ,6 ,6 ,6 ,9 ,0 ,0 ,10},
	{0 ,1 ,7 ,0 ,0 ,1 ,9 ,9 ,1 ,0 ,0 ,1 , 0},
	{0 ,1 ,1 ,1 ,0 ,1 ,0 ,0 ,0 ,1 ,0 ,1 , 0},
	{0 ,0 ,0 ,1 ,1 ,1 ,0 ,0 ,0 ,0 ,1 ,1 , 0},
};
int MAP_another_country_supermarket[30][30]{
	{1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1},
	{1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,3 ,3 ,3 ,3 , 1},
	{1 ,0 ,0 ,0 ,5 ,5 ,5 ,0 ,0 ,0 ,0 ,0 , 1},
	{1 ,0 ,0 ,0 ,5 ,5 ,5 ,0 ,3 ,3 ,3 ,3 , 1},
	{1 ,3 ,3 ,3 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 1},
	{1 ,3 ,3 ,3 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 1},
	{2 ,0 ,11,0 ,0 ,3 ,3 ,0 ,3 ,3 ,1 ,0 , 1},
	{2 ,0 ,0 ,0 ,0 ,3 ,3 ,0 ,3 ,3 ,1 ,0 , 1},
	{2 ,0 ,0 ,0 ,0 ,3 ,3 ,0 ,3 ,3 ,1 ,0 , 1},
	{2 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,3 ,1 ,7 , 1},
	{9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 , 9},
};
int MAP_another_country_road[30][30]{
	{10,1 ,1 ,16,10,10,10,10,10,10,10,10,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,11,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,11,0 ,0 ,0 ,0 ,0 ,16},
	{10,0 ,1 ,1 ,8 ,1 ,0 ,0 ,1 ,1 ,1 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,11,0 ,0 ,0 ,10},
	{10,0 ,0 ,11,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,14,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,10,10,10,10,10,10,10,10,10,10,10,10},
};
int MAP_another_country_subway[30][30]{
	{1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,10,10,10,10},
	{9 ,0 ,0 ,0 ,0 ,4 ,5 ,0 ,1 ,0 ,0 ,0 ,10},
	{9 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,0 ,3 ,3 ,10},
	{9 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,0 ,15,3 ,10},
	{2 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,0 ,0 ,0 ,10},
	{2 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{2 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{9 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1 ,0 ,3 ,3 ,10},
	{9 ,3 ,3 ,3 ,3 ,3 ,0 ,0 ,1 ,0 ,3 ,14,10},
	{9 ,0 ,11,0 ,0 ,0 ,0 ,0 ,1 ,0 ,0 ,0 ,10},
	{1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,0 ,1 ,1 ,1 ,10},
};
int MAP_thinking[30][30]{
	{10,10,2 ,10,10,-1,10,10,-1,10,10,10,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,-1,0 ,-1,10},
	{10,0 ,0 ,-1,0 ,0 ,0 ,-1,0 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,-1,0 ,0 ,0 ,-1,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,-1,0 ,0 ,0 ,0 ,0 ,-1},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,10},
	{-1,0 ,0 ,-1,0 ,0 ,0 ,0 ,0 ,-1,8 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,8 ,0 ,0 ,0 ,10},
	{10,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,-1},
	{10,10,10,-1,10,-1,10,10,10,-1,10,10,10},
};
//-1:man	0：空气	1：墙	2：门	3：桌	4：壁	5：炉 	6：床	7:厕	8：花	9：窗	10:空气墙 	11:人 	12.铁 	13.砧 	14. 猫 15.鸟 16.闩 	17.纸（结局） 
int MAP[30][30]{
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
	{0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 , 0},
};
//剧情
string main_story[1000]={
	"你睁开了眼，四周是那么的熟悉...",//0
	"这里是后院，零零散散地散布着一些花...",//1
	"如今的集市已经没有多少人了...",//2
	"人：这里有一封信，你能帮我带给BIRD吗，\n它应该在--blacksmith's Workshop--\n\n_______________________________",//3
	"锵锵的噪声，很有规律...",//4
	"人：BIRD吗？我想它回家了..\n去——BIRD_home——找它吧.\n\n_______________________________",//5
	"叽叽喳喳，一阵鸟叫声扑面而来..." ,//6
	"BIRD:嗨，好久不见~\n我:欸我有一封信要给你，这里。\nBIRD:哦？" ,//7
	"幽静的的地方，似乎有点太安静了...",//8
	"人：剩下的地方，就只有你自己探索了，留意每一个细节...\n我往你的背包里加入了一张纸条，在结局的时候就可以看到上面的内容了~",//9
	"TT?有点耳熟？！",//10
	"T.T.:Hi,最近还好吗？\n我：还行\nT.T.:那好嘛，对了，有个东西给你，放你背包里了\n我：行，一会看看...",//11
	"阴暗潮湿，但暗藏线索",//12
	"人：嘿，竟然找到了，不妨给你张密码对应表吧...",//13
	"阴暗潮湿的地方...", //14
	"阴暗潮湿的地方+一只猫...",//15
	"怎么还有啊...", //16
	"坚持下去，马上就能看到曙光了..." ,//17 
	"那个人是...我？！\n坏了，出现幻觉了...",//18 
	"这里是...好像之前没来过...", //19
	"人：Hai, peu-pue teuma keu hana?\n我：他们在说什么？！",//20
	"另一个bird的家？去看看...",//21
	"Buruen:Peukah? Peu lagee ngon teuribah?\n我:天哪！它在说什么？！\nBuruen:Maaf, lon te faham makna nyan...\n我:(看来需要一个翻译器...",//22
	"哦天，这个超市真敞亮！",//23
	"人:Hoi, nyoe pue teulsah keu yang?\n我:额，我需要一个翻译器...\n人:Oke, limah kuntum meuraseh~",//24
	"这里的街道真热闹...",//25
	"人:你好~,要花费5朵花购买--钥匙2--吗？", //26
	"这里，钥匙..." ,//27
	"曾经很多人的一家小店...",//28 
	"人:嗨，你要什么口味的SUBWAY?",//29
	"为什么？为什么这么多我？？？\n来自内心的声音:回家吧...",//30 
	"同样的房间...和一张纸...",//31
	"走完了这一个世界，很小，又很大..." ,//32
	
};
string _2ed_story[1000]={
	"Night night~", //0
	"Good morning~", //1
	"排山倒海。。。\n抽象派。。。。", //2
	"还没做新地图呢awa~",//3
	"一朵暗红色的花，有什么用呢？",//4
	"该剧情还没有开始，先去探索其他的吧~" ,//5 
	"喵~~\n这只猫猫真可爱~" ,//6
	"叽叽叽，喳喳喳，你好再见！！！",//7 
	"你没有足够的交易物品...",//8
	"购买成功",//9
	"你无法打开...",//10 
	"成功打开了-闩-",//11 
};





//刷新屏幕
void Set()//把循环里的cls用这个替换 
{
	HANDLE hOut;
	COORD pos={0,0};
	hOut=GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition(hOut,pos); 
}
void Hide()//放在主函数一开始 
{
	HANDLE				hOut;
	CONSOLE_CURSOR_INFO	curInfo;
	
	hOut=GetStdHandle(STD_OUTPUT_HANDLE); 
	curInfo.dwSize=1;
	curInfo.bVisible=0;
	SetConsoleCursorInfo(hOut,&curInfo);
} 
//强制清屏
void Clear(int time){
	
	Sleep(time);
	system("cls");
} 


//level控制相关
void level_plus(int s){
	//如果当前等级==s-1 那么设置等级为s
	if(now_level==s-1){
		now_level=s;
	} 
} 


//地图替换相关11*13
void change_MAP(string s){
	if(s=="myroom"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_myroom[i][j];
			}
		}
		now_MAP="myroom";
	}
	if(s=="yard"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_yard[i][j];
			}
		}
		now_MAP="yard";
	}
	if(s=="market"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_market[i][j];
			}
		}
		now_MAP="market";
	}
	if(s=="blacksmith_Workshop"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_blacksmith_Workshop[i][j];
			}
		}
		now_MAP="blacksmith_Workshop";
	}
	if(s=="BIRD_home"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_BIRD_home[i][j];
			}
		}
		now_MAP="BIRD_home";
	}
	if(s=="outside"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_outside[i][j];
			}
		}
		now_MAP="outside";
	}
	if(s=="TT_home"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_TT_home[i][j];
			}
		}
		now_MAP="TT_home";
	}
	if(s=="tube_1"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_tube_1[i][j];
			}
		}
		now_MAP="tube_1";
	}
	if(s=="tube_2"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_tube_2[i][j];
			}
		}
		now_MAP="tube_2";
	}
	if(s=="tube_3"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_tube_3[i][j];
			}
		}
		now_MAP="tube_3";
	}
	if(s=="tube_4"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_tube_4[i][j];
			}
		}
		now_MAP="tube_4";
	}
	if(s=="tube_5"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_tube_5[i][j];
			}
		}
		now_MAP="tube_5";
	}
	if(s=="another_country"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_another_country[i][j];
			}
		}
		now_MAP="another_country";
	}
	if(s=="another_country_Buruen_home"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_another_country_Buruen_home[i][j];
			}
		}
		now_MAP="another_country_Buruen_home";
	}
	if(s=="another_country_supermarket"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_another_country_supermarket[i][j];
			}
		}
		now_MAP="another_country_supermarket";
	}
	if(s=="another_country_road"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_another_country_road[i][j];
			}
		}
		now_MAP="another_country_road";
	}
	if(s=="another_country_subway"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_another_country_subway[i][j];
			}
		}
		now_MAP="another_country_subway";
	}
	if(s=="thinking"){
		for(int i=0;i<11;i++){
			for(int j=0;j<13;j++){
				MAP[i][j]=MAP_thinking[i][j];
			}
		}
		now_MAP="thinking";
	}
	
	
	player_x=2;
	player_y=2;
	Last_player_x=1;
	Last_player_y=1;
}
//地图选择相关
//↓输入
string Select_Map(){
	system("cls");
	cout<<"__________________\n";
	cout<<"选择地图\n";
	cout<<"1.yard\n2.market\n3.blacksmith_Workshop\n4.BIRD_home\n5.outside\n6.TT_home\n7.tube_1\n8.tube_2\n9.tube_3\n10.tube_4\n11.tube_5\n12.another_country\n13.another_country_Buruen_home\n14.another_country_supermarket\n15.another_country_road\n16.another_country_subway\n17.thinking\nN.myroom\n";
	string s;
	cin>>s;
	system("cls");
	return s;
}
//↓实际操作
void reSelect_Map(string s){
	system("cls");
	cout<<"___________________\n";
	cout<<"等待地图刷新...";
	change_MAP(s);
	Sleep(1000);
	system("cls");
	
}

//地图彩蛋
//↓替换相关 
void MAP_egg(string s,int x,int y,int need_level,int n){
	if(now_level>=need_level){
		if(s=="yard"){
			MAP_yard[x][y]=n;
		}
		if(s=="another_country_road"){
			MAP_another_country_road[x][y]=n;
		}
		if(s=="myroom"){
			MAP_myroom[x][y]=n;
		}
	}
	
	
}
void MAP_egg_change(string s){
	if(s=="yard"){
		MAP_egg(s,4,5,17,11);
	}
	if(s=="another_country_road"){
		MAP_egg(s,0,3,0,2);
		MAP_egg(s,4,12,0,2);
	}
	if(s=="myroom"){
		MAP_egg(s,4,2,19,17); 
	}
}

//判定目标置否能移动
bool can_move(char s){
	if(s=='W' and MAP[player_x-1][player_y]==0){
		return 1;
	}else{
		if(s=='S' and MAP[player_x+1][player_y]==0){
			return 1;
		}else{
			if(s=='A' and MAP[player_x][player_y-1]==0){
				return 1;
			}else{
				if(s=='D' and MAP[player_x][player_y+1]==0){
					return 1;
				}
			}
		}
	}
	return 0;
} 
//判断当前坐标是否有可交互物品
bool is_interactive(int x,int y){
	for(int i=0;i<how_long;i++){
		
		if(can_interaction[MAP[x][y]]==1){
			return 1;
		}
	}
	return 0;
}
//判断周围是否有可交互物品 
int look_around(int x,int y){
	
	if(is_interactive(x+1,y)==1){
		return MAP[x+1][y];
	}
	if(is_interactive(x-1,y)==1){
		return MAP[x-1][y];
	}
	if(is_interactive(x,y+1)==1){
		return MAP[x][y+1];
	}
	if(is_interactive(x,y-1)){
		return MAP[x][y-1];
	}
	return -1;
}

//控制方向 
void change_player_sids(char s){
	char ch=s;
	
	if(ch=='W' and can_move(ch)==1){
		Last_player_x=player_x;
		Last_player_y=player_y;
		player_x--;
	}
	if(ch=='S' and can_move(ch)==1){
		Last_player_x=player_x;
		Last_player_y=player_y;
		player_x++;
	}
	if(ch=='A' and can_move(ch)==1){
		Last_player_x=player_x;
		Last_player_y=player_y;		
		player_y--;
	}
	if(ch=='D' and can_move(ch)==1){
		Last_player_x=player_x;
		Last_player_y=player_y;
		player_y++;
	}
}
//处理二维数组
void Handle(){
	
	MAP[player_x][player_y]=-1;
	MAP[Last_player_x][Last_player_y]=0;
}
//图像映射
void Put_on(){
	Handle();
	for(int i=0;i<11;i++){
		for(int j=0;j<13;j++){
			if(MAP[i][j]==-1){
				printf("我");
			}else{
				cout<<identifier[MAP[i][j]];
				
			}
			
		}
		cout<<endl;
	}
} 
//背包相关
int cnt_bag=0;//记录背包中有多少个物品
int bag_Subscript=0;//记录背包中的最大下标
bool bag_is_open=0;
//↓加入背包
void put_inbag(string s){
	for(int i=0;i<10000;i++){
		if(bag[i]==""){
			bag[i]=s;
			cnt_bag++;
			bag_Subscript++;
			return;
		}
	}
}
//↓移除背包
void put_outbag(string s,int n){
	int m=0;
	int i=0;
	while(m<n){
		if(bag[i]==s){
			bag[i]="";
			cnt_bag--;
			m++;
		}
		i++;
	}
	return;
}
//↓从背包中寻找s的个数
int find_bag(string s){
	int cnt=0;
	for(int i=0;i<10000;i++){
		if(bag[i]==s){
			cnt++;
			
		}
	}
	return cnt;
}
//↓背包的显示
void show_bag(char s){
	if(s=='E' and bag_is_open==0){
		bag_is_open=1;
		system("cls");
		cout<<"\n__________________\n背包\n\n";
		
		for(int i=0;i<bag_Subscript;i++){
			if(bag[i]!=""){
				cout<<bag[i]<<" ";
			}
			
		}
		cout<<"\n\n按下[B]以关闭背包";
		
	}
	if(s=='B' and bag_is_open==1){
		bag_is_open=0;
		system("cls");
//		Put_on();
	}
}
//剧情相关 
void telling_main_stories(int now){
	cout<<"\n\n_____________________\n\n"<<main_story[now]<<"\n";
}
void telling_2ed_stories(int now){
	
	cout<<"\n\n_____________________\n\n"<<_2ed_story[now]<<"\n";
}
//地图切换影响主剧情和当前进度控制
void changeMAP_mainstories(){
	if(now_MAP=="myroom"){
		if(now_level<19){
			telling_main_stories(0);
		}
		if(now_level>=19){
			telling_main_stories(31);
		}
		
	}
	if(now_MAP=="yard"){
		telling_main_stories(1);
		level_plus(1);
	}
	if(now_MAP=="market"){
		telling_main_stories(2);
		level_plus(2);
	}
	if(now_MAP=="blacksmith_Workshop"){
		telling_main_stories(4);
		level_plus(4);
	}
	if(now_MAP=="BIRD_home"){
		telling_main_stories(6);
		level_plus(6);
	}
	if(now_MAP=="outside"){
		telling_main_stories(8);
		level_plus(8);
	}
	if(now_MAP=="TT_home"){
		telling_main_stories(10);
		level_plus(10);
	}
	if(now_MAP=="tube_1"){
		telling_main_stories(12);
		
	}
	if(now_MAP=="tube_2"){
		telling_main_stories(14);
		
	}
	if(now_MAP=="tube_3"){
		telling_main_stories(15);
		
	}
	if(now_MAP=="tube_4"){
		telling_main_stories(16);
		
	}
	if(now_MAP=="tube_5"){
		telling_main_stories(18);
		level_plus(13);
		
	}
	if(now_MAP=="another_country"){
		telling_main_stories(19);
		level_plus(14);
		
	}
	if(now_MAP=="another_country_Buruen_home"){
		telling_main_stories(21);
		level_plus(15);
		
	}
	if(now_MAP=="another_country_supermarket"){
		telling_main_stories(23);
		level_plus(17);
		
		MAP_egg_change("yard");
	}
	if(now_MAP=="another_country_road"){
		telling_main_stories(25);
	}
	if(now_MAP=="another_country_subway"){
		telling_main_stories(28);
	}
	if(now_MAP=="thinking"){
		telling_main_stories(30);
		level_plus(19);
		MAP_egg_change("myroom");
	}
	

} 
//控制交互相关
void interaction(int s,char a){
	if(s!=-1){
		if(a=='F'){
			system("cls");
			if(s==6){
				
				telling_2ed_stories(0);
//				if(have_sleep == 0)
//				{
//					now_level += 9;
//					have_sleep = 1;
//				}
				Sleep(2000);
				system("cls");
				telling_2ed_stories(1);
				
				
			}
			if(s==7){
				
				telling_2ed_stories(2);
				
				
			}
			if(s==2){
				reSelect_Map(Select_Map());
			}
			if(s==8){
				
				telling_2ed_stories(4);
				put_inbag("花");
				
			}
			if(s==11){
				if(now_level>=2 and now_MAP=="market"){
					telling_main_stories(3);
					if(find_bag("信-1")==0){
						put_inbag("信-1");
						level_plus(3);
					}
	
				}else if(now_level>=3 and now_MAP=="blacksmith_Workshop"){
					telling_main_stories(5);
					level_plus(5);
				}else if(now_level>=6 and now_MAP=="BIRD_home"){
					telling_main_stories(7);
					level_plus(7);
					put_outbag("信-1",1);
				}else if(now_level>=8 and now_MAP=="outside"){
					telling_main_stories(9);
					if(find_bag("纸条")==0){
						put_inbag("纸条"); 
					}
					level_plus(9);
				}else if(now_level>=10 and now_MAP=="TT_home"){
					telling_main_stories(11);
					if(find_bag("钥匙-1")==0){
						put_inbag("钥匙-1"); 
					}
					level_plus(11);
					
				}else if(now_level>=11 and now_MAP=="tube_1"){
					telling_main_stories(13);
					if(find_bag("密码对应表")==0){
						put_inbag("密码对应表"); 
					}
				}else if(now_level>=11 and now_MAP=="tube_4"){
					telling_main_stories(17);
					level_plus(12);
				}else if(now_level>=14 and now_MAP=="another_country"){
					telling_main_stories(20);
				}else if(now_level>=15 and now_MAP=="another_country_Buruen_home"){
					telling_main_stories(22);
					level_plus(16);
				}else if(now_level>=17 and now_MAP=="another_country_supermarket"){
					telling_main_stories(24);
					Sleep(3000);
					if(find_bag("花")>=5){
						put_outbag("花",5);
						put_inbag("翻译器");
						level_plus(18);
						telling_2ed_stories(9);
					}else{
						telling_2ed_stories(8);
					}
				}else if(now_level>=17 and now_MAP=="yard"){
					telling_main_stories(27);
					
					put_inbag("钥匙-2");
				
				}else if(now_level>=18 and now_MAP=="another_country_road"){
					telling_main_stories(26);
					Sleep(3000);
					if(find_bag("花")>=5){
						put_outbag("花",5);
						put_inbag("钥匙-2");
						level_plus(18);
						telling_2ed_stories(9);
					}else{
						telling_2ed_stories(8);
					}
					
				}else if(now_level>=18 and now_MAP=="another_country_subway"){
					telling_main_stories(29);
					
				}else{
					telling_2ed_stories(5);
				}
				
				
			}
			if(s==14){
				
				telling_2ed_stories(6);
//				now_level++;
			}
			if(s==15){
				
				telling_2ed_stories(7);
				
			}
			if(s==16){
				if(find_bag("钥匙-2")>=1){
					
					put_outbag("钥匙-2",1);
					telling_2ed_stories(11);
					MAP_egg_change(now_MAP);
					change_MAP(now_MAP);
				}else{
					telling_2ed_stories(10);
				}
				
			}
			if(s==17){
				if(find_bag("密码对应表")>=1 and find_bag("钥匙-1")){
					
					put_outbag("密码对应表",1);
					put_outbag("钥匙-1",1);
					telling_main_stories(32);
				}else{
					telling_2ed_stories(10);
				}
			}
			Sleep(4000);
			system("cls");
//			cout<<"按下方向键以移动" ;
//			Sleep(1000);
//			system("cls");
			Put_on();
			return;
		}
	}
}


//提示符
void output(int s){
	if(s!=-1){
		cout<<"\n\n_____________________\n\n"<<"点击[F]与 "<<identifier[s]<<"  交互                  ";
	}else{
		cout<<"\n\n_____________________\n\n"<<"没有可交互的 物品                 ";
	}
	cout<<"\n\n按下[E]以打开背包";
	cout<<"\n\nnow level："<<now_level;
} 
int main() {
	
	//初始化
	Hide();
	char last_enter;
	
	change_MAP("myroom");
	
	Put_on();
	while(1){
		Set();
		
		char last_enter=_getch();
		
		
		
		
//		cout<<"\n"; 
//		cout<<"player_x:"<<player_x<<"	"<<"player_y:"<<player_y;
//		cout<<"\n";
//		cout<<"[Last]player_x:"<<Last_player_x<<"	"<<"player_y:"<<Last_player_y;
//		cout<<"\n";
//		Handle();
		show_bag(last_enter);
		if(bag_is_open==0){
			change_player_sids(last_enter);
			Put_on();
			changeMAP_mainstories();
			output(look_around(player_x,player_y));
			interaction(look_around(player_x,player_y),last_enter);
		}
		
		
	}
	
	
	
	return 0;
}
