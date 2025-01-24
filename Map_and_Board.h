#ifndef __MAP_H_
#define __MAP_H_
#include <array>
#include <vector>
using namespace std;

#define WIDTH 60
#define HEIGHT 21


// final level까지 진행!
extern bool finalEnd;
// score write window(scoreboard, mission)
extern WINDOW *score;
extern WINDOW *mission;
// 미션(length, item, poision, gate) 벡터
extern vector<int> missions;


// wondow. put any key if you want to start.
void start_game();
// level 4 finish window. 자동 종료.
void end_game();
// set game
void set_game();
// current window remove -> new map draw.
void Map(int level=1);
// score, mission window 생성.
void score_and_mission();
// score, mission 'show' window.
void draw_frame(WINDOW *win, const char *ch);
// score, mission window 업데이트.
void board_update(WINDOW *board, const vector<int> &v);

#endif
