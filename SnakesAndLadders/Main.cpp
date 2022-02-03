#include "Includes.h"

#include "console.h"
#include "Dice.h"
#include "Player.h"
#include "BoardElement.h"
#include "Board.h"

int main()
{
	//generate random seed for dice
	srand(static_cast<unsigned int>(time(0)));

	const int WINDOW_HEIGHT = 900;
	const int WINDOW_WIDTH = 1200;
	const std::string WINDOW_TITLE = "Snakes & Ladders";

	const int BOARD_SIZE = 25;
	const int NUM_OF_ELEMENTS = 6;
	const int DICE_SIDES = 6;
	const int NUM_OF_PLAYERS = 2;

	Console::setWindowTitle(WINDOW_TITLE); //set the window title
	Console::setWindowSize(WINDOW_HEIGHT, WINDOW_WIDTH); //set the size of the console window

	Dice die(DICE_SIDES); //create dice object 
	Player players[NUM_OF_PLAYERS]; //create array of players

	//set each players name & roll a dice for each one to determine who goes first
	for (int i = 0; i < NUM_OF_PLAYERS; i++)
	{
		std::cout << "Enter Player " << i + 1 << "'s name: ";
		std::string name;
		std::cin >> name;
		players[i].setName(name);
		players[i].setNumRolled(die.RollDice());
	}

	int highest = 0; //used to store the highest rolled num
	int highestPIndex = 0; //used to store the index of the player with the highest roll

	//determine which player rolled the highest number
	for (int i = 0; i < NUM_OF_PLAYERS; i++)
	{
		std::cout << players[i].getName() << " rolled: " << players[i].getNumRolled() << std::endl;
		if (players[i].getNumRolled() > highest)
		{
			highest = players[i].getNumRolled();
			highestPIndex = i;
		}
	}

	//output who goes first
	std::cout << players[highestPIndex].getName() << " goes first." << std::endl;

	Console::pause("Press any key to roll the dice."); //wait for user input

	BoardElement bElements[NUM_OF_ELEMENTS]; //create array of elements

	//init board elements (not a good way of doing this, needs to be changed)
	for (int i = 0; i < NUM_OF_ELEMENTS; i++)
	{
		Position p;
		p.start = Dice::GetRandomNum(BOARD_SIZE - 1, BOARD_SIZE - 10);
		p.end = Dice::GetRandomNum(BOARD_SIZE - 1);

		bElements[i].setPos(p);
		if (p.start > p.end)
		{
			bElements[i].setType(0);
		}
		else
		{
			bElements[i].setType(1);
		}
	}

	//create board
	Board board(BOARD_SIZE, bElements, NUM_OF_ELEMENTS, players, die, highestPIndex, NUM_OF_PLAYERS);
	board.play(); // play the game

	return 0;
}