#include "Board.h"

Board::Board(int size, BoardElement elems[], int eCount, Player p[], Dice d, bool p1F)
{
	this->boardSize = size;
	this->bElems = elems;
	this->bElemCount = eCount;
	this->players = p;
	this->die = d;
	this->p1Start = p1F;
	initBoard();
}

//Method to initialise the board
void Board::initBoard()
{
	this->p1Pos = this->players[0].getCurrentPos();
	this->p2Pos = this->players[1].getCurrentPos();
	this->pCounter = this->p1Start ? 0 : 1; //if p1Start then pCounter = 0 else = 1

	std::vector<int> boardVec(this->boardSize);
	std::vector<int>::iterator iter = boardVec.begin();

	//insert numbers from 1 to the size of the board into the boardVec
	for (int i = 1; i <= this->boardSize; i++)
	{
		boardVec.insert(iter++, i);
	}
}

void Board::play()
{
	//check if either player has reached the final square
	while (p1Pos != this->boardSize || p2Pos != this->boardSize)
	{
		Player p = this->players[this->pCounter % 2];

		int roll = this->die.RollDice(); //roll the dice
		int newPos = p.getCurrentPos() + roll;

		p.setNumRolled(roll);

		std::string outStr;
		bool onElem;

		//check the roll will not take the player over highest sqaure on the board
		if ((newPos) <= this->boardSize)
		{
			p.setCurrentPos(newPos);
			p.incNumMoves();

			//Check if the player landed on a snake/ladder
			for (int i = 0; i < this->bElemCount; i++)
			{
				if (newPos == this->bElems[i].getPos().start)
				{
					onElement(bElems[i], p, outStr);
					onElem = true;
				}
			}

			if (!onElem)
			{
				outStr = p.getName() + " rolled a " + std::to_string(p.getNumRolled()) + " and moves to sqaure " + std::to_string(p.getCurrentPos());
			}
		}
		else //Player rolled over the final number
		{
			outStr = p.getName() + " rolled a " + std::to_string(p.getNumRolled()) + " so stays on sqaure " + std::to_string(p.getCurrentPos());
		}

		std::cout << outStr << std::endl;
		this->pCounter++;
	}

	std::string winStr = this->players[this->pCounter % 2].getName() + " IS THE WINNER!";
	saveToFile();

	std::cout << "";
}

void Board::onElement(BoardElement bElem, Player &p, std::string &outStr)
{
	std::string elemType = bElem.getType();
	Position pos = bElem.getPos();

	p.setCurrentPos(pos.end);

	outStr = p.getName() + " landed on a " + elemType + "(" + std::to_string(pos.start) + ")" + " and moves to sqaure " + std::to_string(pos.end);
}

void Board::saveToFile()
{
	Player p = this->players[this->pCounter % 2];
	std::ofstream outFile;
	outFile.open("Winner.txt");
	outFile << p.getName() << " won the game in " << p.getNumMoves() << " moves!";
	outFile.close();
}

