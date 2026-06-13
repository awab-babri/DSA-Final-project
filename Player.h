#ifndef PLAYER_H
#define PLAYER_H

#include "Card.h"

class Player
{
public:
    Card hole[2];

    int handRank;
    int highValue;

    Player()
    {
        handRank = 0;
        highValue = 0;
    }

};

#endif