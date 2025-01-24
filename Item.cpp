#include <ncurses.h>
#include <iostream>
#include <cstdlib>
#include "Item.h"
#include "Map_and_Board.h"

Growth::Growth(Head &head, Body &body) : hd(&head), bd(&body) {
	while(true){
		srand(time(NULL));
		x = rand()%(WIDTH-2)+1;
		y = rand()%(HEIGHT-2)+1;
		pos = (mvinch(y, x) & A_CHARTEXT);
		if(pos == '1' || pos == '2' || pos == 'H' || pos == 'B' || pos == '+' || pos == '-' || pos == 'G') continue;
		else break;
	}
	attron(COLOR_PAIR(4));
	mvprintw(y, x, "+");
	attroff(COLOR_PAIR(4));
	refresh();

	t = time(NULL);
}
int Growth::GrowthRule() {
	if (15 <= time(NULL) - t) {
		mvprintw(y, x, " ");
		refresh();
		return -1;
	}

	if (y == (*hd).getY() && x == (*hd).getX()) {
		mvprintw(y, x, " ");
		(*bd).plus_body();
		setItemState(true);
		return -1;
	}
	return 0;
}


Poison::Poison(Head &head, Body &body) : hd(&head), bd(&body) {
	while(true){
		srand(time(NULL));
		x = rand()%(WIDTH-2)+1;
		y = rand()%(HEIGHT-2)+1;
		pos = (mvinch(y, x) & A_CHARTEXT);
		if(pos == '1' || pos == '2' || pos == 'H' || pos == 'B' || pos == '+' || pos == '-' || pos == 'G') continue;
		else break;
	}

	attron(COLOR_PAIR(5));
	mvprintw(y, x, "-");
	attroff(COLOR_PAIR(5));
	refresh();

	t = time(NULL);
}

int Poison::PoisonRule() {
	if (15 <= time(NULL) - t) {
		mvprintw(y, x, " ");
		refresh();
		return -1;
	}

	if (y == (*hd).getY() && x == (*hd).getX()) {
		mvprintw(y, x, " ");
		(*bd).minus_body();
		setItemState(true);
		return -1;
	}
	return 0;
}


Item::Item(Growth growth){ growp = growth; }
Item::Item(Poison poison){ poisp = poison; }

int Item::rule(){
		if (growp.getX()!=0) { return growp.GrowthRule(); }
		else{ return poisp.PoisonRule(); }
}

void Item::itemClear(){
		if (growp.getX()!=0) { mvprintw(growp.getY(), growp.getX(), " "); }
		else{ mvprintw(poisp.getY(), poisp.getX(), " "); }
}

int Item::checkGP(){
	if(growp.getX()!=0){
		if(growp.getItemState()==true) return 1;
	}
	else{
		if(poisp.getItemState()==true) return 2;
	}
	return 0;
}
