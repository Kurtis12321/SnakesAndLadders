#include "Dice.h"

//constructor
Dice::Dice(int sides)
{
	this->numSides = sides;
}

//Function to get a random number within the range of the dice sides
int Dice::RollDice()
{
	return rand() % this->numSides + 1;
}