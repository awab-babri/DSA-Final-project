#ifndef DECK_H
#define DECK_H

#include <algorithm>
#include <random>
#include "Stack.h"
#include "Card.h"
using namespace std;


class Deck
{
private:
    Stack<int> cards;

public:

    Deck()
    {
        for (int i = 1; i <= 52; i++)
        {
            cards.push(i);
        }
    }

    void shuffleDeck()
    {
        int arr[52];

        for (int i = 0; i < 52; i++)
        {
            arr[i] = i + 1;
        }

        random_device rd;
        mt19937 g(rd());
        shuffle(arr, arr + 52, g);
    

        for (int i = 0; i < 52; i++)
        {
            cards.push(arr[i]);
        }
    }

    Card drawCard()
    {
        int num = cards.pop();

        int rank = ((num - 1) % 13) + 2;
        int suitGroup = (num - 1) / 13;

        char suit;

        if (suitGroup == 0)
            suit = 'H';

        else if (suitGroup == 1)
            suit = 'D';

        else if (suitGroup == 2)
            suit = 'C';

        else
            suit = 'S';

        return Card(rank, suit);
    }

    void removeHelper(int target, Stack<int>& temp)
    {
        if (cards.isEmpty())
        return;

        int current = cards.pop();

        if (current == target)
        return; 

        removeHelper(target, temp);

        temp.push(current);  
    }


    void removeCard(Card c){

        int suit;

        if (c.suit == 'H')      
            suit = 0;
        else if (c.suit == 'D') 
            suit = 1;
        else if (c.suit == 'C') 
            suit = 2;
        else                    
            suit = 3;

        int target = (suit * 13) + (c.rank - 2) + 1;

        Stack<int> temp;

        removeHelper(target, temp);

        
        while (!temp.isEmpty())
            cards.push(temp.pop());
    }

};

#endif
