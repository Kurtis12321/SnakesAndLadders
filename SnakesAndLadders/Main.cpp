#include "Includes.h"

//use array or something for snakes and ladders to search each move
//board class
//board element class

int main()
{
	//generate random seed for dice
	srand(static_cast<unsigned int>(time(0)));

	const int WINDOW_HEIGHT = 900;
	const int WINDO_WIDTH = 1200;
	const std::string WINDOW_TITLE = "Snakes & Ladders";

	const int BOARD_SIZE = 25;
	const int DICE_SIDES = 6;

	Console::setWindowTitle(WINDOW_TITLE);
	Console::setWindowSize(WINDOW_HEIGHT, WINDO_WIDTH);

	BoardElement bElements[6];
	Board board(BOARD_SIZE, bElements);


	int player1Roll = 0;
	int player2Roll= 0;



	Dice die(DICE_SIDES);

	player1Roll = die.RollDice();
	player2Roll = die.RollDice();

	std::cout << "Player 1 rolled: " << player1Roll << std::endl;
	std::cout << "Player 2 rolled: " << player2Roll << std::endl;

	if (player1Roll > player2Roll)
	{
		std::cout << "Player 1 goes first";
	}
	else
	{
		std::cout << "Player 2 goes first";
	}

	return 0;
}