#ifndef CARD_H
#define CARD_H

class Card
{
public:
    int rank;
    char suit;

    Card()
    {
        rank = 0;
        suit = ' ';
    }

    Card(int r, char s)
    {
        rank = r;
        suit = s;
    }
};

#endif