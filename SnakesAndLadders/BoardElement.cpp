#include "BoardElement.h"

BoardElement::BoardElement(int startPos, int endPos, int type)
{
	pos.start = startPos;
	pos.end = endPos;
	elemType = type;
}

void BoardElement::setPos(Position p)
{
	pos = p;
}

Position BoardElement::getPos()
{
	return pos;
}

void BoardElement::setType(int t)
{
	elemType = t;
}

int BoardElement::getType()
{
	return elemType;
}