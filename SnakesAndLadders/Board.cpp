#include "Board.h"

//Constructor
Board::Board(int size, BoardElement elems[], int eCount, Player p[], Dice d, int i, int numOfP)
{
	this->boardSize = size;
	this->bElems = elems;
	this->bElemCount = eCount;
	this->players = p;
	this->die = d;
	this->pCounter = i;
	this->numOfPlayers = numOfP;
	initBoard();
}

//Method to initialise the board
void Board::initBoard()
{	
	//insert numbers from 1 to the size of the board into the boardVec
	for (int i = 1; i <= this->boardSize; i++)
	{
		boardVec.push_back(i); //add to back of vector
	}
}

//Play method
//Method that plays the game
void Board::play()
{
	//create a new player to store the player who is playing
	//index = pCounter % numOfPlayers | e.g. if 5 turns have been taken then 5 mod 2 = player 1
	Player p = this->players[this->pCounter % numOfPlayers];

	//check if current player has reached the final square
	while (p.getCurrentPos() != this->boardSize)
	{
		//set p to the current player
		p = this->players[this->pCounter % numOfPlayers];

		int roll = this->die.RollDice(); //roll the dice
		int newPos = p.getCurrentPos() + roll; //add the roll to the current pos

		//set num rolled to roll
		p.setNumRolled(roll);

		std::string outStr; //string used to store the result of the move
		bool onElem = false; //bool used to check if player is on a board element

		//check the roll will not take the player over highest sqaure on the board
		if (newPos <= this->boardSize)
		{
			//set current position & increment number of moves
			p.setCurrentPos(newPos);
			p.incNumMoves();

			//Check if the player landed on a snake/ladder
			for (int i = 0; i < this->bElemCount; i++)
			{
				//if the player landed on the start position of an element then move them to the end
				if (newPos == this->bElems[i].getPos().start)
				{
					onElement(bElems[i], p, outStr);
					onElem = true;
				}
			}

			//player did not land on an element
			if (!onElem)
			{
				outStr = p.getName() + " rolled a " + std::to_string(p.getNumRolled()) + " and moves to sqaure " + std::to_string(p.getCurrentPos());
			}
		}
		else //Player rolled over the final number
		{
			outStr = p.getName() + " rolled a " + std::to_string(p.getNumRolled()) + " so stays on sqaure " + std::to_string(p.getCurrentPos());
		}

		//set the player in the array to modified player
		this->players[this->pCounter % numOfPlayers] = p;

		displayBoard();

		std::cout << outStr << std::endl; //output the result of the move

		if (newPos != 25)
		{
			this->pCounter++; //increment the player counter

			//pause the game
			Console::pause(this->players[this->pCounter % numOfPlayers].getName() + "'s turn. Press any key to roll the dice.");
		}
	}

	saveToFile(); //save the winner and num of moves to a file.

	//create a string with the winner and output
	std::string winStr = this->players[this->pCounter % this->numOfPlayers].getName() + " IS THE WINNER!";
	std::cout << winStr;
}

//Method to move a player if they landed on an element
void Board::onElement(BoardElement bElem, Player &p, std::string &outStr)
{
	std::string elemType = bElem.getType(); //get the type of element landed on (snake/ladder)
	Position pos = bElem.getPos(); //get the position of the element

	p.setCurrentPos(pos.end); //set the position of the player to the end position of the element

	outStr = p.getName() + " landed on a " + elemType + "(" + std::to_string(pos.start) + ")" + " and moves to sqaure " + std::to_string(pos.end);
}

//Method to save the winner of the game to a file
void Board::saveToFile()
{
	//get the last player to play
	Player p = this->players[this->pCounter % this->numOfPlayers];

	//add the winners name and number of moves to a file.
	std::ofstream outFile;
	outFile.open("Winner.txt");
	outFile << p.getName() << " won the game in " << p.getNumMoves() << " moves!";
	outFile.close();
}

//Method to display the board and all elements on it
void Board::displayBoard()
{
	Console::clear();
	int vecCount = 0;
	for (int i = 0; i < 5; i++)
	{
		Console::setCursorPosition(5 - i, 2);
		for (int j = 0; j < 5; j++)
		{
			std::cout << this->boardVec[vecCount++] << " ";
		}
	}
	Console::setCursorPosition(7, 0);
}