#include "Includes.h"

using namespace std;
//use array or something for snakes and ladders to search each move
//board class
//board element class

int main()
{
	srand(static_cast<unsigned int>(time(0)));

	int boardSize = 25;
	int diceSides = 6;

	int player1Roll = 0;
	int player2Roll= 0;

	vector<int> boardVec(boardSize);
	vector<int>::iterator iter;

	int count = 1;
	//fill vector with values from 1 to 25
	for (iter = boardVec.begin(); iter != boardVec.end(); iter++)
	{
		boardVec.insert(iter, count);
		count++;
	}

	Dice die(diceSides);

	player1Roll = die.RollDice();
	player2Roll = die.RollDice();

	cout << "Player 1 rolled: " << player1Roll << endl;
	cout << "Player 2 rolled: " << player2Roll << endl;

	if (player1Roll > player2Roll)
	{
		cout << "Player 1 goes first";
	}
	else
	{
		cout << "Player 2 goes first";
	}

	return 0;
}