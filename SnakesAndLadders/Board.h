#ifndef BOARD_H
#define BOARD_H

#include "Includes.h"

class Board
{
public:
	Board(int, BoardElement[], int, Player[], Dice, bool);
	void play();
private:
	bool p1Start;
	int boardSize;
	int bElemCount;
	Dice die;
	Player *players;
	BoardElement *bElems;

	int p1Pos;
	int p2Pos;
	int pCounter;

	void initBoard();
	void onElement(BoardElement, Player&, std::string&);
	void saveToFile();
};

#endif //BOARD_H