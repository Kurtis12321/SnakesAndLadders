#ifndef BOARD_H
#define BOARD_H

#include "Player.h"
#include "BoardElement.h"
#include "Dice.h"
#include "console.h"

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

	std::vector<int> boardVec; //vec used to store each square of the board

	int pCounter; //used to determine which players turn it is

	void initBoard();
	void onElement(BoardElement, Player&, std::string&);
	void saveToFile();
	void displayBoard();
};

#endif //BOARD_H