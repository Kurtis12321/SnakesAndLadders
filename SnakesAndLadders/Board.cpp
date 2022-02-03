#include "Board.h"

//Constructor
//Args :: size = Board Size :: elems[] = array of elements :: eCout = num of elems :: p[] = array of players
// d = dice object :: i = highest player index :: numOfP = num of players
Board::Board(int size, BoardElement elems[], int eCount, Player p[], Dice d, int i, int numOfP)
{
	this->boardSize = size;
	this->bElems = elems;
	this->bElemCount = eCount;
	this->players = p;
	this->die = d;
	this->pCounter = i;
	this->numOfPlayers = numOfP;
}

//Method to initialise the board
//Add each sqaures number to a vector
//if the square contains a snake/ladder add a negative number
void Board::init()
{	
	//insert numbers from 1 to the size of the board into the boardVec
	for (int i = 1; i <= this->boardSize; i++)
	{
		//used to determine if elem is a snake or ladder
		bool snake = false; 
		bool ladder = false;
		
		for (int j = 0; j < this->bElemCount; j++)
		{
			if (i == (this->bElems[j].getPos().start) || i == (this->bElems[j].getPos().end)) //index == start/end pos
			{
				switch (this->bElems[j].getNumType())
				{
				case 0: //snake
					snake = true;
					break;
				case 1: //ladder
					ladder = true;
					break;
				}
			}
		}

		//check if the sqaure was a snake/ladder or normal
		if (snake)
		{
			this->boardVec.push_back(-1); //snake = -1
		}
		else if (ladder)
		{
			this->boardVec.push_back(-2); //ladder = -2
		}
		else
		{
			this->boardVec.push_back(i); //add to back of vector
		}
	}
}

//Play method
//Method that plays the game
//Rolls the dice and moves the player
void Board::play()
{
	//create a new player to store the player who is playing
	//index = pCounter % numOfPlayers | e.g. if 5 turns have been taken then 5 mod 2 = player 1
	Player p = this->players[this->pCounter % this->numOfPlayers];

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

		displayBoard(); //display the board on screen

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

//Method to move a player if they landed on an element (snake/ladder)
void Board::onElement(BoardElement bElem, Player &p, std::string &outStr)
{
	std::string elemType = bElem.getType(); //get the type of element landed on (snake/ladder)
	Position pos = bElem.getPos(); //get the position of the element

	p.setCurrentPos(pos.end); //set the position of the player to the end position of the element

	outStr = p.getName() + " rolled a " + std::to_string(p.getNumRolled()) + " and landed on a " + elemType + "(" + std::to_string(pos.start) + ")" + " and moves to sqaure " + std::to_string(pos.end);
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
	Console::clear(); //clear the screen
	
	std::vector<std::string> pPositions; //player positions
	std::vector<std::string> sPositions; //snake positions
	std::vector<std::string> lPositions; //ladder positions

	getPositions(pPositions, sPositions, lPositions);

	//output snake positions
	Console::setColour(Console::YELLOW);
	std::cout << "Snakes:  ";
	for (int i = 0; i < sPositions.size(); i++)
	{
		std::cout << sPositions[i] << "  |  ";
	}
	std::cout << std::endl;

	//output ladder positions
	Console::setColour(Console::AQUA);
	std::cout << "Ladders: ";
	for (int i = 0; i < lPositions.size(); i++)
	{
		std::cout << lPositions[i] << "  |  ";
	}
	std::cout << std::endl;

	//output player positions
	Console::setColour(Console::RED);
	std::cout << "Players: ";
	for (int i = 0; i < pPositions.size(); i++)
	{
		std::cout << pPositions[i] << "  |  ";
	}
	std::cout << std::endl;

	//reset the font colour
	Console::setColour(Console::WHITE);

	int numRows = 5;
	int numCols = 5;
	int num = 0;

	int y = Console::getCursorPosition().Y;

	//output game board
	for (int i = 0; i < numRows; i++) //vertical loop
	{
		//set cursor pos to bottom of board and go up each time
		Console::setCursorPosition((y + numRows) - i, 2);

		for (int j = 0; j < numCols; j++) //horizontal loop
		{
			bool elem = false; //used to check if num is an element

			switch (this->boardVec[num])
			{
			case -1:
				Console::setColour(Console::YELLOW);
				elem = true;
				break;
			case -2:
				Console::setColour(Console::AQUA);
				elem = true;
				break;
			}

			//check if the number is a player postion
			for (int k = 0; k < this->numOfPlayers; k++)
			{
				if (this->boardVec[num] == this->players[k].getCurrentPos())
				{
					Console::setColour(Console::RED); //set the number to red
				}
			}

			if (num < 10) //if less than 10 then use 2 spaces for formatting
			{
				if (elem) //check if its an element
				{
					std::cout << (num) + 1 << "  "; //use num as the position in the vec will be negative
				}
				else
				{
					std::cout << this->boardVec[num] << "  ";
				}
			}
			else
			{
				if (elem)
				{
					std::cout << (num) + 1 << " ";
				}
				else
				{
					std::cout << this->boardVec[num] << " ";
				}
			}

			Console::setColour(Console::WHITE);
			num++;
		}
	}

	Console::setCursorPosition((y + numRows) + 3, 0); //set cursor pos below the board
}

//function to get player and element positions and add them to a vector by reference
void Board::getPositions(std::vector<std::string> &playerVec, std::vector<std::string>& snakeVec, std::vector<std::string>& ladderVec)
{
	//loop through each player add their name & position to playerVec
	for (int i = 0; i < this->numOfPlayers; i++)
	{
		playerVec.push_back(this->players[i].getName() + " : " + std::to_string(this->players[i].getCurrentPos()));
	}

	//loop through each board element and add its position to the relevent vector
	for (int i = 0; i < this->bElemCount; i++)
	{
		switch (bElems[i].getNumType())
		{
		case 0: //snake
			snakeVec.push_back(std::to_string(bElems[i].getPos().start) + " - " + std::to_string(bElems[i].getPos().end));
			break;
		case 1: //ladder
			ladderVec.push_back(std::to_string(bElems[i].getPos().start) + " - " + std::to_string(bElems[i].getPos().end));
			break;
		}
	}
}