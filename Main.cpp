#include <ncurses.h>
#include <iostream>
#include "Rules.h"
#include "Item.h"
#include "Gate.h"
#include "Map_and_Board.h"


int main()
{
	set_game();
	start_game();
	Map(1);
	Snake sn;
	if(finalEnd==true)
		return 0;

	char a = getch();
	while(a != 'q') {
		if(a == 'r') {
			sn.reset();
			sn.move();

			if(finalEnd == true)
        return 0;
		}
		a = getch();
	}
	endwin();

	return 0;
}
