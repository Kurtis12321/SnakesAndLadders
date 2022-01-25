#include "Board.h"

Board::Board(int size, BoardElement elems[])
{
	boardSize = size;
	initBoard(size, elems);
}

//Method to initialise the board
void Board::initBoard(int size, BoardElement elems[])
{
	std::vector<int> boardVec(size);
	std::vector<int>::iterator iter = boardVec.begin();

	for (int i = 0; i < size; i++)
	{
		boardVec.insert(iter++, i + 1);
	}

}

