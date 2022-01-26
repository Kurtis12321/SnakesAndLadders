#include "Includes.h"

//use array or something for snakes and ladders to search each move
//board class
//board element class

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

	Console::setWindowTitle(WINDOW_TITLE);
	Console::setWindowSize(WINDOW_HEIGHT, WINDOW_WIDTH);

	Dice die(DICE_SIDES);

	Player players[NUM_OF_PLAYERS];

	std::string p1Name;
	std::string p2Name;

	std::cout << "Enter Player 1's name: ";
	std::cin >> p1Name;
	std::cout << "Enter Player 2's name: ";
	std::cin >> p2Name;

	players[0].setName(p1Name);
	players[1].setName(p2Name);

	int p1Roll = die.RollDice();
	int p2Roll = die.RollDice();

	std::cout << players[0].getName() << " rolled: " << p1Roll << std::endl;
	std::cout << players[1].getName() << " rolled: " << p2Roll << std::endl;

	//is p1Roll bigger than p2Roll, if yes then p1 is first
	bool p1First = p1Roll > p2Roll ? true : false;
	if (p1First)
	{
		std::cout << players[0].getName() << " goes first" << std::endl;
	}
	else
	{
		std::cout << players[1].getName() << " goes first" << std::endl;
	}

	BoardElement bElements[NUM_OF_ELEMENTS];

	//need to initialise board elements

	Board board(BOARD_SIZE, bElements, NUM_OF_ELEMENTS, players, die, p1First);
	board.play();

	return 0;
}