#ifndef __RULES_H_
#define __RULES_H_
#include <vector>
using namespace std;

class Head {
    int y, x;
public:
    Head();
    void init();

    int getY() { return y; }
    int getX() { return x; }

    void h_position(int i, int j);
    void show();
};


#define MAXLEN 100
class Body {
public:
    int len; int x[MAXLEN] = { 0 }, y[MAXLEN] = { 0 };
    Body();
    void init();

    void b_position(int i, int j);
    void show();

    void plus_body();
    void minus_body();

    void del();

};


class Snake {
    Head hd; Body bd;
    time_t time_item; time_t time_gate;
    static bool GameOver;
  	bool gateValue = false; bool enterGate = false;
    int timer = 0;
    vector<int> state = {3,0,0,0,3};
     int level = 1;
     bool levelUp = false;
public:
    Snake();

    void move();
    void input_keyboard(int y, int x);

    int snake_control(float secs);
    static void fail();
    static void success();

    void makeItem();
    void itemRule();

    void makeGate();
    void passingGate();

    void countGrowth(){ state[1]++; }
    void countPoison() { state[2]++; }
    void plusBody() { state[0]++; }
    void minusBody() { state[0]--; }
    void countGate() { state[3]++; }
    void checkMission();
    void reset();
};

#endif
