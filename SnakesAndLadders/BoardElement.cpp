#include "BoardElement.h"

BoardElement::BoardElement(int startPos, int endPos, int type)
{
	this->pos.start = startPos;
	this->pos.end = endPos;
	this->elemType = type;
}

void BoardElement::init(int bSize)
{
	//do while (get a random number for each pos - if they are the same get new ones.
	do
	{
		//get random start pos : max = bsize - 1(not last sqaure)
		this->pos.start = Dice::GetRandomNum(bSize - 1);
		//get random end pos : max = bsize - 2(not last 2 sqaures)
		//min = not the first few sqaures
		this->pos.end = Dice::GetRandomNum(bSize - 2, 3);
	} while (this->pos.start == this->pos.end);


	//decide if this element is a snake or ladder
	if (this->pos.start > this->pos.end)
	{
		this->elemType = 0; //snake
	}
	else
	{
		this->elemType = 1; //ladder
	}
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

//Function to return the type of element as a string
std::string BoardElement::getType()
{
	switch (this->elemType)
	{
	case 0: return "Snake";
	case 1: return "Ladder";
	}
}

//Function to return the type of element as an integer
int BoardElement::getNumType()
{
	return this->elemType;
}