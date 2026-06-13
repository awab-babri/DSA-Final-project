#ifndef EVALUATOR_H
#define EVALUATOR_H

#include "Card.h"
#include <iostream>
using namespace std;

class Evaluator
{
public:

    static void sortRanks(Card arr[], int size)
    {
        for (int i = 0; i < size - 1; i++)
        {
            for (int j = 0; j < size - i - 1; j++)
            {
                if (arr[j].rank > arr[j + 1].rank)
                {
                    Card temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }

    static int evaluate(Card total[], int size)
    {
        int freq[15] = { 0 };
        int suitFreq[4] = { 0 };

        for (int i = 0; i < size; i++)
        {
            freq[total[i].rank]++;

            if (total[i].suit == 'H')
                suitFreq[0]++;

            else if (total[i].suit == 'D')
                suitFreq[1]++;

            else if (total[i].suit == 'C')
                suitFreq[2]++;

            else
                suitFreq[3]++;
        }

        bool pair = false;
        bool trips = false;
        bool quads = false;
        int pairCount = 0;

        for (int i = 2; i <= 14; i++)
        {
            if (freq[i] == 2)
            {
                pair = true;
                pairCount++;
            }

            if (freq[i] == 3)
                trips = true;

            if (freq[i] == 4)
                quads = true;
        }

        bool flush = false;

        for (int i = 0; i < 4; i++)
        {
            if (suitFreq[i] >= 5)
                flush = true;
        }

        sortRanks(total, size);

        bool straight = false;
        int consecutive = 1;

        for (int i = 0; i < size - 1; i++)
        {
            if (total[i].rank + 1 == total[i + 1].rank)
            {
                consecutive++;

                if (consecutive >= 5)
                    straight = true;
            }
            else if (total[i].rank != total[i + 1].rank)
            {
                consecutive = 1;
            }
        }

        if (straight && flush)
            return 9;

        if (quads)
            return 8;

        if (trips && pair)
            return 7;

        if (flush)
            return 6;

        if (straight)
            return 5;

        if (trips)
            return 4;

        if (pairCount >= 2)
            return 3;

        if (pair)
            return 2;

        return 1;
    }

    static int handValue(Card total[], int size)
    {
        int freq[15] = {0};
        for (int i = 0; i < size; i++)
            freq[total[i].rank]++;

        int rank = evaluate(total, size);

        // 8 = Four of a kind, 4 = Three of a kind, 2 = One Pair, 3 = Two Pair
        if (rank == 8 || rank == 4 || rank == 2 || rank == 3)
        {
            int target = -1;
            if(rank == 8){
                target = 4;
            }
            else if(rank == 4 || rank == 7){
                target = 3;
            }
            else{
                target = 2;
            }
            for (int r = 14; r >= 2; r--)
                if (freq[r] == target)
                    return r;
        }

        // Full house — highest trips rank
        if (rank == 7)
        {
            for (int r = 14; r >= 2; r--)
                if (freq[r] == 3)
                    return r;
        }

        // Straight, Flush, Straight Flush, High Card — highest card in hand
        sortRanks(total, size);
        return total[size - 1].rank;
    }

    static void printHandName(int rank)
    {
        if (rank == 9)
            cout << "Straight Flush";

        else if (rank == 8)
            cout << "Four of a Kind";

        else if (rank == 7)
            cout << "Full House";

        else if (rank == 6)
            cout << "Flush";

        else if (rank == 5)
            cout << "Straight";

        else if (rank == 4)
            cout << "Three of a Kind";

        else if (rank == 3)
            cout << "Two Pair";

        else if (rank == 2)
            cout << "One Pair";

        else
            cout << "High Card";
    }
};

#endif