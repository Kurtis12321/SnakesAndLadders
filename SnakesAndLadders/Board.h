#ifndef BOARD_H
#define BOARD_H

#include "Player.h"
#include "BoardElement.h"
#include "Dice.h"

class Board
{
public:
	Board(int, BoardElement[], int, Player[], Dice, int, int);
	void play();
private:
	int playerStartIndex;
	int numOfPlayers;
	int boardSize;
	int bElemCount;
	Dice die;
	Player* players;
	BoardElement* bElems;

	int pCounter;

	void initBoard();
	void onElement(BoardElement, Player&, std::string&);
	void saveToFile();
};

#endif //BOARD_H