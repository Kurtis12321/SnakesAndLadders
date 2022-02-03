#ifndef PLAYER_H
#define PLAYER_H

#include "Includes.h"

class Player
{
public:
    Player(std::string = "Player", int = 0, int = 0);

    void setName(std::string);
    std::string getName();

    void setNumRolled(int);
    int getNumRolled();

    void setNumMoves(int);
    void incNumMoves(int = 1);
    int getNumMoves();

    void setCurrentPos(int);
    int getCurrentPos();

private:
    std::string pName; //player name
    int numRolled; //number rolled
    int numMoves; //number of moves taken
    int currentPos; //current position on the board
};

#endif //PLAYER_H