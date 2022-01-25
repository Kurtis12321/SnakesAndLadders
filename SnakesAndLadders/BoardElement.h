#ifndef BOARDELEMENT_H
#define BOARDELEMENT_H

#include "Includes.h"

//A struct used to store the position of board elements
struct Position
{
	int start, end;
	Position(int startPos = 0, int endPos = 0) : start(startPos), end(endPos) {} //constructor
};

class BoardElement
{
public:
	enum TYPE
	{
		SNAKE,
		LADDER
	};

	BoardElement(int=0, int=0, int=0);

	void setPos(Position);
	Position getPos();

	void setType(int);
	int getType();
private:
	Position pos;
	int elemType;
};

#endif //BOARDELEMENT_H