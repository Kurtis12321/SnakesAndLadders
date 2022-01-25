#include "Dice.h"

//constructor
Dice::Dice(int sides = 6)
{
	numSides = sides;
}

//Function to get a random number within the range of the dice sides
int Dice::RollDice()
{
	return rand() % numSides + 1;
}