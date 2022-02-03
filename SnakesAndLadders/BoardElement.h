#ifndef BOARDELEMENT_H
#define BOARDELEMENT_H

#include "Includes.h"
#include "Dice.h"

//A struct used to store the position of board elements
struct Position
{
	int start, end;
	Position(int startPos = 0, int endPos = 0) : start(startPos), end(endPos) {} //constructor
};

class BoardElement
{
public:
	BoardElement(int=0, int=0, int=0);

	void init(int);

	void setPos(Position);
	Position getPos();

	void setType(int);
	std::string getType();
	int getNumType();
private:
	Position pos;
	int elemType;
};

#endif //BOARDELEMENT_H