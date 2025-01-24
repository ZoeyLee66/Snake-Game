#include <ncurses.h>
#include <cstdlib>
#include "Rules.h"
#include "Item.h"
#include "Gate.h"
#include "Map_and_Board.h"

vector<Item> item;
Gate gate;

Head::Head() {
    init();
}

void Head::init() {
    y = HEIGHT/2; x = WIDTH/2;
    show();
}


void Head::h_position(int i, int j) {
  y += i, x += j;
}

void Head::show() {
    attron(COLOR_PAIR(3));
    mvprintw(y, x, "H");
    attroff(COLOR_PAIR(3));
}


Body::Body() {
    init();
}

void Body::init() {
    len = 2; std::fill_n(x, MAXLEN, 0); std::fill_n(y, MAXLEN, 0);
    y[0] = y[1] = HEIGHT/2;
    x[0] = WIDTH/2+1; x[1] = x[0]+1;
    show();
}

void Body::b_position(int i, int j) {
    del();
    int by, bx, py, px;
    by = y[0]; bx = x[0];
    y[0] = i; x[0] = j;
    for (int l = 1; l < len; l++) {
        py = y[l]; px = x[l];
        y[l] = by; x[l] = bx;
        by = py; bx = px;
    }
}

void Body::show() {
    attron(COLOR_PAIR(8));
    for (int i = 0; i < len; i++) {
        mvprintw(y[i], x[i], "B");
    }
    attroff(COLOR_PAIR(8));
}

void Body::plus_body() {
    y[len] = 2 * y[len - 1] - y[len - 2];
    x[len] = 2 * x[len - 1] - x[len - 2];
    len++;
}

void Body::minus_body() {
    mvprintw(y[len - 1], x[len - 1], " ");
    y[len - 1] = 0; x[len - 1] = 0; len--;

    if (len < 2) { Snake::fail(); }
}

void Body::del() {
    mvprintw(y[len - 1], x[len - 1], " ");
}



bool Snake::GameOver = false;

Snake::Snake(){
  board_update(score, state);
  time_item = time(NULL);
  time_gate = time(NULL);
  move();
}

void Snake::move() {
  while (!GameOver) {

      makeItem();

      if(state[0]>state[4]) board_update(score, state);


      if(timer == 1) {
      	input_keyboard(gate.keyinyx[0], gate.keyinyx[1]);
        snake_control(0.4);
        continue;
      }

      makeGate();


      if(hd.getY()==bd.y[0]){
        if(hd.getX()>bd.x[0]) {
          input_keyboard(0,1);
          snake_control(0.4);
        }
        else {
          input_keyboard(0,-1);
          snake_control(0.4);
        }
      }

      else{
        if(hd.getY()>bd.y[0]) {
          input_keyboard(1,0);
          snake_control(0.4);
        }
        else {
          input_keyboard(-1,0);
          snake_control(0.4);
        }
      }


      if(levelUp){

        if(level==4) {
          end_game();
          return;
        }
        level++;
        success();
        reset();

      }

    }
 level = 1;
}

void Snake::input_keyboard(int y, int x) {

    for (int i = 0; i < bd.len; i++) {
        if (((hd.getY() + y) == bd.y[i]) && ((hd.getX() + x) == bd.x[i])) {
            fail(); return;
        }
    }

    if ((mvinch(hd.getY() + y, hd.getX() + x) & A_CHARTEXT) == '1' || hd.getY() + y < 0 || hd.getY() + y > HEIGHT-1 || hd.getX() + x < 0 || hd.getX() + x > WIDTH-1) {
      beep(); fail(); return;
      }

    bd.b_position(hd.getY(), hd.getX());
    hd.h_position(y, x);

    itemRule();
    passingGate();
    if(enterGate){ timer++; }

    if(timer >= bd.len+1) {
        countGate();
        gate.go_back();
        enterGate = false;
        gateValue = false;
        timer = 0;
        time_gate = time(NULL);
        checkMission();
    }
    if(levelUp){
      if(level==4) {
        end_game();
        return;
      }
      level++;
      success();
      reset();

    }

    hd.show(); bd.show();
    refresh();
}

int Snake::snake_control(float secs) {
    clock_t snakeControl = secs * CLOCKS_PER_SEC;
    clock_t start = clock();
    while ((clock() - start) < snakeControl){
      makeItem();
      if(GameOver == true) break;
      char key;
      if(key=getch()){
        switch(key){
          case 'w':
            input_keyboard(-1,0);
            start = clock();
            break;
          case 's':
            input_keyboard(1,0);
            start = clock();
            break;
          case 'd':
            input_keyboard(0,1);
            start = clock();
            break;
          case 'a':
            input_keyboard(0,-1);
            start = clock();
            break;
      }
      key = '\0';
    }
  }
    return 0;
}

void Snake::fail() {
    mvprintw(2, WIDTH/2-2, "Fail");
    mvprintw(4, WIDTH/2-16, "retry: press 'R' // quit: press 'Q'");

    refresh();
    GameOver = true;
}

void Snake::success() {
    mvprintw(2, WIDTH/2-2, "Mission clear!");
    mvprintw(4, WIDTH/2-13, "move to the next stage: press 'N'");
    refresh();
    char N = getch();
    while(N !='n'){ N = getch();}
    nodelay(stdscr, 1);

    GameOver = false;
}

void Snake::makeItem() {
    if(time(NULL) - time_item > 3) {

      if (item.size() <= 2) {
          srand(time(NULL));
          if (rand() % 2 == 0) {
            Growth g(hd, bd);
            Item i(g);
            item.emplace_back(i);
          }
          else {
            Poison p(hd, bd);
            Item i(p);
            item.emplace_back(i);
          }
      }
    time_item = time(NULL);
  }
}

void Snake::itemRule(){
      for(int i = item.size()-1; i >=0; i--) {
        if(item[i].rule() == -1){
          if(item[i].checkGP()==1) {
            plusBody(); countGrowth();
            checkMission();
          }
          else if(item[i].checkGP()==2) {
            minusBody(); countPoison();
            checkMission();
          }
          item.erase(item.begin() + i);
        }
      }
}

void Snake::makeGate() {
  if(time(NULL) - time_gate > 10) {
      if (gateValue) return;
      gate = Gate(hd, bd);
      gateValue = true;
      time_gate = time(NULL);
  }
}

void Snake::passingGate() {
    if(!gateValue || timer) return;

    int n = gate.pass_head();
    if(n == 1) {
      gateValue = false;
      gate.go_back();
      time_gate = time(NULL);
      return;
    }
    if(n == -1) {
      enterGate = true;
      return;
    }
}

void Snake::checkMission(){
  if(state[0]>state[4]) {
    state[4] = state[0];
  }
  board_update(score, state);
  int cnt=0;
  if(missions[0]<=state[4]){
    mvwprintw(mission, 3, 8, "V");
    cnt++;
  }
  for(int i=1; i<4; i++){
    if(missions[i]<=state[i]) {
      mvwprintw(mission, 3+i, 8, "V");
      cnt++;
    }
  }
  wrefresh(mission);
  if(cnt==4) {
    levelUp = true;
  }
}


void Snake::reset(){
  for(int i = item.size()-1; i >=0; i--) {
    item[i].itemClear();
    item.erase(item.begin() + i);
  }
  gate.go_back();
  gateValue = false;
  enterGate = false;
  timer = 0;

  Map(level);
  state = {3, 0, 0, 0, 3};
  board_update(score, state);
  hd.init(); bd.init();

  GameOver = false;
  levelUp = false;
  time_item = time(NULL);
  time_gate = time(NULL);
}
