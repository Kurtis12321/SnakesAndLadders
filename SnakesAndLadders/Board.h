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
	int playerStartIndex; //stores the index of the player to go first
	int numOfPlayers; //stores the number of players
	int boardSize; //stores the board size
	int bElemCount; //stores the number of elements on the bard
	Dice die;
	Player* players; //Player array
	BoardElement* bElems; //Element array

	std::vector<int> boardVec; //vec used to store each square of the board

	int pCounter; //used to determine which players turn it is

	void initBoard();
	void onElement(BoardElement, Player&, std::string&);
	void saveToFile();
	void displayBoard();
	void getPositions(std::vector<std::string>&, std::vector<std::string>&, std::vector<std::string>&);
};

#endif //BOARD_H