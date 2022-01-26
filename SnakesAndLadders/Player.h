#ifndef PLAYER_H
#define PLAYER_H

#include "Includes.h"

class Player
{
public:
    Player(std::string = "Player 1", int = 0, int = 0);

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
    std::string pName;
    int numRolled;
    int numMoves;
    int currentPos;
};

#endif //PLAYER_H