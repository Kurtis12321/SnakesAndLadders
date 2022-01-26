#include "Player.h"

//default constructor
Player::Player(std::string playerName, int numOfMoves, int pos)
{
	this->pName = playerName;
	this->numMoves = numOfMoves;
	this->currentPos = pos;
}

void Player::setName(std::string str)
{
	this->pName = str;
}

std::string Player::getName()
{
	return this->pName;
}

void Player::setNumRolled(int num)
{
	this->numRolled = num;
}

int Player::getNumRolled()
{
	return this->numRolled;
}

void Player::setNumMoves(int num)
{
	this->numMoves = num;
}

void Player::incNumMoves(int num)
{
	this->numMoves += num;
}

int Player::getNumMoves()
{
	return this->numMoves;
}

void Player::setCurrentPos(int num)
{
	this->currentPos = num;
}

int Player::getCurrentPos()
{
	return this->currentPos;
}