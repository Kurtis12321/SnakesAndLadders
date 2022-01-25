#ifndef BOARD_H
#define BOARD_H

#include "Includes.h"

class Board
{
public:
	Board(int, BoardElement[]);
private:
	int boardSize;
	void initBoard(int, BoardElement[]);

};

#endif //BOARD_H