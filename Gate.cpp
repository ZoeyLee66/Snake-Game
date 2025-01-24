#include <ncurses.h>
#include <cstdlib>
#include "Gate.h"
#include "Map_and_Board.h"
extern vector<array<int, 2>> wall;

Gate::Gate(Head &head, Body &body) : hd(&head), bd(&body) {}

Gate& Gate::operator=(const Gate& g){
	hd = g.hd; bd = g.bd;
	init();
	return *this;
}

void Gate::init() {
		srand(time(NULL));
		int i = rand()%wall.size();
		int j = rand()%wall.size();
		x1 = wall[i][1], x2 = wall[j][1];
		y1 = wall[i][0], y2 = wall[j][0];
		attron(COLOR_PAIR(6));
		mvprintw(y1, x1, "G");
		while (i == j) {
			srand(time(NULL));
			j = rand()%wall.size();
			x2 = wall[j][1];
			y2 = wall[j][0];
		}
		mvprintw(y2, x2, "G");
		attroff(COLOR_PAIR(6));
		t = time(NULL);
		refresh();
}

void Gate::go_back() {
	attron(COLOR_PAIR(2));
	mvprintw(y1, x1, "1");
	mvprintw(y2, x2, "1");
	attroff(COLOR_PAIR(2));
	refresh();
}

int Gate::pass_head() {
	if (time(NULL) - t > 25) {
		go_back();
		return 1;
	}

	int head_y = hd->getY(); int head_x = hd->getX();
	int body_y = bd->y[0]; int body_x = bd->x[0];
	int y = head_y-body_y; int x = head_x-body_x;
	if(head_y == y1 && head_x == x1){
		//because we have two gates, so we can have two situations
		if (y2 == 0) hd->h_position(-head_y+y2+1, -head_x+x2);
		else if (y2 == HEIGHT-1) hd->h_position(-head_y+y2-1, -head_x+x2);
		else if (x2 == 0) hd->h_position(-head_y+y2, -head_x+x2+1);
		else if (x2 == WIDTH-1) hd->h_position(-head_y+y2, -head_x+x2-1);
		else if(y){
			if ((mvinch(y2+y, x2+x) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y2+y, -head_x+x2+x);
			else if ((mvinch(y2-x, x2-y) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y2-x, -head_x+x2-y);
			else if ((mvinch(y2+x, x2+y) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y2+x, -head_x+x2+y);
			else hd->h_position(-head_y+y2-y, -head_x+x2-x);
		}
		else{
			if ((mvinch(y2+y, x2+x) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y2+y, -head_x+x2+x);
			else if ((mvinch(y2+x, x2+y) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y2+x, -head_x+x2+y);
			else if ((mvinch(y2-x, x2-y) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y2-x, -head_x+x2-y);
			else hd->h_position(-head_y+y2-y, -head_x+x2-x);
		}
		keyinyx[0] = hd->getY()-y2;
		keyinyx[1] = hd->getX()-x2;
		return -1;
	}
	else if(head_y == y2 && head_x == x2){
		if (y1 == 0) hd->h_position(-head_y+y1+1, -head_x+x1);
		else if (y1 == HEIGHT-1) hd->h_position(-head_y+y1-1, -head_x+x1);
		else if (x1 == 0) hd->h_position(-head_y+y1, -head_x+x1+1);
		else if (x1 == WIDTH-1) hd->h_position(-head_y+y1, -head_x+x1-1);
		else if(y){
			if ((mvinch(y1+y, x1+x) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y1+y, -head_x+x1+x);
			else if ((mvinch(y1-x, x1-y) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y1-x, -head_x+x1-y);
			else if ((mvinch(y1+x, x1+y) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y1+x, -head_x+x1+y);
			else hd->h_position(-head_y+y1-y, -head_x+x1-x);
		}
		else{
			if ((mvinch(y1+y, x1+x) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y1+y, -head_x+x1+x);
			else if ((mvinch(y1+x, x1+y) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y1+x, -head_x+x1+y);
			else if ((mvinch(y1-x, x1-y) & A_CHARTEXT) != '1')
			hd->h_position(-head_y+y1-x, -head_x+x1-y);
			else hd->h_position(-head_y+y1-y, -head_x+x1-x);
		}
		keyinyx[0] = hd->getY()-y1;
		keyinyx[1] = hd->getX()-x1;
		return -1;
	}
	return 0;
}
