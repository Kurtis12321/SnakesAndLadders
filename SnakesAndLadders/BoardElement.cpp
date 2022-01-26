#include "BoardElement.h"

BoardElement::BoardElement(int startPos, int endPos, int type)
{
	this->pos.start = startPos;
	this->pos.end = endPos;
	this->elemType = type;
}

void BoardElement::setPos(Position p)
{
	this->pos = p;
}

Position BoardElement::getPos()
{
	return this->pos;
}

void BoardElement::setType(int t)
{
	this->elemType = t;
}

std::string BoardElement::getType()
{
	switch (this->elemType)
	{
	case 0: return "Snake";
	case 1: return "Ladder";
	}
}