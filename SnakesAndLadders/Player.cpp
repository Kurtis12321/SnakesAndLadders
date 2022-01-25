#include "Player.h"

//default constructor
Player::Player(std::string playerName, int numOfMoves, int pos)
{
	pName = playerName;
	numMoves = numOfMoves;
	currentPos = pos;
}

void Player::setName(std::string str)
{
	pName = str;
}

std::string Player::getName()
{
	return pName;
}

void Player::setNumRolled(int num)
{
	numRolled = num;
}

int Player::getNumRolled()
{
	return numRolled;
}

void Player::setNumMoves(int num)
{
	numMoves = num;
}

int Player::getNumMoves()
{
	return numMoves;
}

void Player::setCurrentPos(int num)
{
	currentPos = num;
}

int Player::getCurrentPos()
{
	return currentPos;
}