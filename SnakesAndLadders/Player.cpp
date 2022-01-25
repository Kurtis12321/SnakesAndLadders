#include "Player.h"

//default constructor
Player::Player(std::string playerName = "Player 1", int numOfMoves = 0)
{
	pName = playerName;
	numMoves = numOfMoves;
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