#ifndef __ITEM_H_
#define __ITEM_H_
#include <ctime>
#include "Rules.h"

class Growth {
	int x = 0, y = 0;
	Head *hd = nullptr; Body *bd = nullptr;
	char pos;
	time_t t;

	bool ItemState = false;

public:
	Growth() {}
	Growth(Head &head, Body &body);

	int getX() { return x; }
	int getY() { return y; }

	int GrowthRule();

	bool getItemState(){ return ItemState;};
	void setItemState(bool b){ ItemState = b; };
};


class Poison {
	int x = 0, y = 0;
	Head *hd = nullptr; Body *bd = nullptr;
	char pos;
	time_t t;
	bool ItemState = false;
	bool isGrowth = false;

public:
	Poison() {}
	Poison(Head &head, Body &body);

	int getX() { return x; }
	int getY() { return y; }

	int PoisonRule();

	bool getItemState(){ return ItemState;};
	void setItemState(bool b){ ItemState = b; };
	};


class Item {
	Growth growp;
	Poison poisp;

public:
	Item(Growth growth);
	Item(Poison poison);

	int rule();
	void itemClear();

	int checkGP();

};



#endif
