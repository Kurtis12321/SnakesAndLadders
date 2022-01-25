#ifndef DICE_H
#define DICE_H

#include "Includes.h"

class Dice
{
public:
	Dice(int = 6);
	int RollDice();
private:
	int numSides;
};

#endif // !DICE_H
