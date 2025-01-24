#include <ncurses.h>
#include <string>
#include <vector>
#include "Map_and_Board.h"

// Gate wall 좌표
vector<array<int, 2>> wall;

bool finalEnd = false;

// score write window(score, mission)
WINDOW *score = newwin(9, 30, 1, 65);
WINDOW *mission;
// 미션(length, item, poison, gate)벡터
vector<int> missions;

void start_game(){
  mvprintw(10, 30, "Press any key to start.");
  refresh();
  int key = getch();

  //while key input---- wait
  while(key=='\0'){}
  // getch()의 delay remove
  nodelay(stdscr, 1);

}

void end_game(){
  delwin(score);
  delwin(mission);
  clear();
  mvprintw(9, 20, "Success!");
  refresh();
  finalEnd = true;
  clock_t delay = 3 * CLOCKS_PER_SEC;
  clock_t start = clock();
  while ((clock() - start) < delay) {}
  endwin();
}

// set the game base settings
void set_game(){
  initscr();
  curs_set(0);  // invisible cursor
  noecho();     // invisible keypad input
  start_color();
	init_pair(1, COLOR_RED, COLOR_WHITE); // background color
	init_pair(2, COLOR_BLUE, COLOR_BLUE); // wall color
  init_pair(10, COLOR_CYAN, COLOR_CYAN);// Immune wall color
  init_pair(3, COLOR_RED, COLOR_RED);  //head color(snake)
  init_pair(8, COLOR_YELLOW, COLOR_YELLOW); //body color(snake)
	init_pair(4, COLOR_GREEN, COLOR_GREEN); // growth item color
  init_pair(5, COLOR_MAGENTA, COLOR_MAGENTA); // poison color
	init_pair(6, COLOR_BLACK, COLOR_BLACK); // gate color
  init_pair(7, COLOR_BLACK, COLOR_CYAN);// scoreboard color
  init_pair(9, COLOR_BLACK, COLOR_GREEN);// Missionboard color

	bkgd(COLOR_PAIR(1));
}


/********60x21***********/

void Map(int level){
  // initialize the window
  clear();
  wall.clear();
  attron(COLOR_PAIR(2));
  // according to level
  switch(level){
    // level 1
    case 1:
      for(int i=3; i<12; i++)
        mvprintw(i, 15, "1");
      for(int i=9; i<18; i++)
        mvprintw(i, 45, "1");

      missions = {5, 2, 1, 1};
      break;

    // level 2
    case 2:
      for(int i=12; i<17; i++){
        mvprintw(i, 15, "1");
        mvprintw(i, 30, "1");
        mvprintw(i, 45, "1");
      }
      for(int i=15; i<46; i++)
        mvprintw(5, i, "1");

      missions = {7, 3, 2, 2};
      break;

    // level 3
    case 3:
      for(int i=14; i<46; i++){
        mvprintw(3, i, "1");
        mvprintw(17, i, "1");
      }
      for(int i=3; i<10; i++)
        mvprintw(i, 45, "1");
      for(int i=11; i<17; i++)
        mvprintw(i, 14, "1");

      for(int i=3; i<9; i++)
        mvprintw(i, 5, "1");
      for(int i=13; i<19; i++)
        mvprintw(i, 54, "1");

      attron(COLOR_PAIR(10));
      mvprintw(3, 45, "2");
      mvprintw(17,14, "2");
      attroff(COLOR_PAIR(10));

      missions = {9, 4, 3, 3};
      break;

    // level 4
    case 4:
      for(int i=4; i<9; i++){
        mvprintw(i, 9, "1");
        mvprintw(i, 48, "1");
      }
      for(int i=12; i<17; i++){
        mvprintw(i, 9, "1");
        mvprintw(i, 48, "1");
      }
      for(int i=10; i<25; i++){
        mvprintw(8, i, "1");
        mvprintw(12, i, "1");
      }
      for(int i=34; i<49; i++){
        mvprintw(4, i, "1");
        mvprintw(16, i, "1");
      }

      attron(COLOR_PAIR(10));
      mvprintw(8, 9, "2");
      mvprintw(12,9, "2");
      mvprintw(4, 48, "2");
      mvprintw(16,48, "2");
      attroff(COLOR_PAIR(10));

      missions = {11, 5, 4, 4};
      break;
  }
    attroff(COLOR_PAIR(2));


    // border
    attron(COLOR_PAIR(2));
    for(int i=0; i<HEIGHT; i++){
      mvprintw(i, 0, "1");
      mvprintw(i, WIDTH-1, "1");
    }
    attroff(COLOR_PAIR(2));


    for(int i=0; i<WIDTH; i++){
      if((i==0) || (i==(WIDTH-1))){
        attron(COLOR_PAIR(10));
        mvprintw(0, i, "2");
        mvprintw(HEIGHT-1, i, "2");
        attron(COLOR_PAIR(10));
        continue;
      }
      attron(COLOR_PAIR(2));
      mvprintw(0, i, "1");
      mvprintw(HEIGHT-1, i, "1");
      attroff(COLOR_PAIR(2));
    }


    // Gate wall
    for(int i = 0; i < HEIGHT; i++) {
      for(int j = 0; j < WIDTH; j++)
        if((mvinch(i, j) & A_CHARTEXT) == '1') {
          array<int, 2> a = {i, j};
          wall.emplace_back(a);
        }
    }
    refresh();
    score_and_mission();
    board_update(mission, missions);
}


// Draw Score & Mission board
void score_and_mission(){
  //score board
  score = newwin(9, 23, 1, 65);
  wbkgd(score, COLOR_PAIR(7));
  mvwprintw(score, 3, 6, "/");
  draw_frame(score, "Score Board");
  // mission board
  mission = newwin(9, 23, 10, 65);
  wbkgd(mission, COLOR_PAIR(9));
  for(int i=3; i<7; i++){
    mvwprintw(mission, i, 7, "( )");
  }
  draw_frame(mission, "Mission");

}

// board(Score & Mission) Frame create
void draw_frame(WINDOW *win, const char *ch){
  wborder(win, '|','|','=','=','#','#','#','#');
  mvwprintw(win, 1, 1, ch);
  mvwprintw(win, 3, 1, "B:");
  mvwprintw(win, 4, 1, "+:");
  mvwprintw(win, 5, 1, "-:");
  mvwprintw(win, 6, 1, "G:");
  wrefresh(win);
}

// board 상태 update
void board_update(WINDOW *board, const vector<int> &v){
    mvwprintw(board, 3, 5, " ");
    const char* body = to_string(v[0]).c_str();
    mvwprintw(board, 3, 4, body);
    const char* plus = to_string(v[1]).c_str();
    mvwprintw(board, 4, 4, plus);
    const char* minus = to_string(v[2]).c_str();
    mvwprintw(board, 5, 4, minus);
    const char* gate = to_string(v[3]).c_str();
    mvwprintw(board, 6, 4, gate);

    // Max length update
    if(v.size()>4){
      const char* Maxlength = to_string(v[4]).c_str();
      mvwprintw(board, 3, 8, Maxlength);
    }

    wrefresh(board);
}
