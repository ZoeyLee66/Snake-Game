## Makefile
CC = g++
CCFLAGS = -g

snake: Main.o Rules.o Item.o Gate.o Map_and_Board.o
	$(CC) $(CCFLAGS) -o $@ $^ -lncurses

clean:
	rm -f *.o

%.o : %.cpp %.h
	$(CC) $(CCFLAGS) -c $<

%.o : %.cpp
	$(CC) $(CCFLAGS) -c $<
