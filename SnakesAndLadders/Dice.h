#ifndef DICE_H
#define DICE_H

#include "Includes.h"

class Dice
{
public:
	Dice(int = 6);
	int RollDice();

	//function to get a random number from 1 to a given max
	static int GetRandomNum(int max) { return rand() % max + 1; }
	//function to get a random number from a given min and max
	static int GetRandomNum(int max, int min) { return rand() % (max - min + 1) + min; }
private:
	int numSides;
};

#endif // !DICE_H
