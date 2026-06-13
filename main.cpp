#include <iostream>
#include <map>
#include "Deck.h"
#include "Evaluator.h"
#include "LinkedList.h"
#include "Player.h"
#include <fstream>

using namespace std;

void printCard(Card c){
    if (c.rank <= 10)
        cout << c.rank;
    else if (c.rank == 11)
        cout << 'J';
    else if (c.rank == 12)
        cout << 'Q';
    else if (c.rank == 13)
        cout << 'K';
    else
        cout << 'A';

    cout << c.suit;
}

void writeCard(ostream& o, Card c) {
    if (c.rank <= 10)
        o << "\"" << c.rank;
    else if (c.rank == 11)
        o << "\"J";
    else if (c.rank == 12)
        o << "\"Q";
    else if (c.rank == 13)
        o << "\"K";
    else
        o << "\"A";

    o << c.suit << "\"";
}

int getCardValue(int rank)
{
    map<int, int> cardValue = {
        {2,  2},  {3,  3},  {4,  4},  {5,  5},
        {6,  6},  {7,  7},  {8,  8},  {9,  9},
        {10, 10}, {11, 11}, {12, 12}, {13, 13}, {14, 14}
    };

    auto it = cardValue.find(rank);
    if (it != cardValue.end())
        return it->second;
    return 0; 
}

void sortDescending(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] < arr[j + 1])
            {
                int temp  = arr[j];
                arr[j]    = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void checkKicker(Player players[], int leaders[], int n, int max, Card Board[])
{
    int rank[6][7] = {{0}};

    for (int i = 0; i < n; i++)
    {
        if (players[i].handRank != max)
            continue;

        rank[i][0] = getCardValue(players[i].hole[0].rank);
        rank[i][1] = getCardValue(players[i].hole[1].rank);
        rank[i][2] = getCardValue(Board[0].rank);
        rank[i][3] = getCardValue(Board[1].rank);
        rank[i][4] = getCardValue(Board[2].rank);
        rank[i][5] = getCardValue(Board[3].rank);
        rank[i][6] = getCardValue(Board[4].rank);

        sortDescending(rank[i], 7);
    }

    bool eliminated[6] = {false};

    for (int i = 0; i < n; i++)
    {
        if (players[i].handRank != max)
        {
            eliminated[i] = true;
            continue;
        }

        for (int j = 0; j < n; j++)
        {
            if (i == j || players[j].handRank != max)
                continue;

            for (int k = 0; k < 7; k++)
            {
                if (rank[i][k] > rank[j][k])   
                    break;
                if (rank[i][k] < rank[j][k])  
                {
                    eliminated[i] = true;
                    break;
                }
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (!eliminated[i])
            leaders[i] = 1;
    }
}


// void tieBreaker(Player players[], int leaders[], int n, int max, Card Board[]){
//     int value = players[0].highValue;
//     for(int i = 0; i < n; i++){
//         if(players[i].handRank == max && players[i].highValue > value){
//             value = players[i].highValue;
//         }
//     }
//     for(int i = 0; i < n; i++){
//         if(players[i].highValue == value && players[i].handRank == max)
//             leaders[i]++;
//     }
// }


double getProbability(Player& player, Card board[], int boardSize, int playerCount)
{
    int simulations = 2000;
    double winCount = 0;
    Deck tempDeck;

    for (int s = 0; s < simulations; s++)
    {
        tempDeck.shuffleDeck();

        for (int i = 0; i < boardSize; i++)
            tempDeck.removeCard(board[i]);
        tempDeck.removeCard(player.hole[0]);
        tempDeck.removeCard(player.hole[1]);

        Card tempBoard[5];
        for (int i = 0; i < boardSize; i++)
            tempBoard[i] = board[i];
        for (int i = boardSize; i < 5; i++)
            tempBoard[i] = tempDeck.drawCard();

        Player tempPlayers[6];
        for (int i = 0; i < playerCount; i++)
        {
            if (i == 0)
            {
                tempPlayers[0].hole[0] = player.hole[0];
                tempPlayers[0].hole[1] = player.hole[1];
            }
            else
            {
                tempPlayers[i].hole[0] = tempDeck.drawCard();
                tempPlayers[i].hole[1] = tempDeck.drawCard();
            }
        }

        for (int i = 0; i < playerCount; i++)
        {
            Card total[7];
            total[0] = tempPlayers[i].hole[0];
            total[1] = tempPlayers[i].hole[1];
            for (int j = 0; j < 5; j++)
                total[j + 2] = tempBoard[j];
            tempPlayers[i].handRank = Evaluator::evaluate(total, 7);
        }

        int bestRank = -1;
        for (int i = 0; i < playerCount; i++)
        {
            if (tempPlayers[i].handRank > bestRank)
                bestRank = tempPlayers[i].handRank;
        }

        bool tie = false;
        for (int i = 0; i < playerCount; i++)
        {
            if (tempPlayers[i].handRank == bestRank)
                tie = true;
        }

        int leaders[6] = {0};

        if (tie){
            checkKicker(tempPlayers, leaders, playerCount, bestRank, tempBoard);
        }

        if (!tie && tempPlayers[0].handRank == bestRank)
            winCount++;
        else if (tie && leaders[0] == 1)
            winCount++;
    }

    return (winCount * 100.0) / simulations;
}

void evaluateRound(ostream& o,Player players[], int n, Card board[], int boardSize)
{
    int best = -1;
    int leader = -1;

    cout << "\n--- Evaluation (Board Size: " << boardSize << ") ---\n";
    o << "\n    \"players\": [";
    for (int i = 0; i < n; i++)
    {
        cout << "Player " << i + 1 << " Cards: ";
        o << "[";
        writeCard(o, players[i].hole[0]);
        printCard(players[i].hole[0]);
        o << ",";
        cout << " ";
        printCard(players[i].hole[1]);
        writeCard(o, players[i].hole[1]);
        cout << "\n";
        if (i < n - 1)
            o << "],";
        else
            o << "]],\n    \"probs\": [";
    }

    if (boardSize != 5) {
        for (int i = 0; i < n; i++)
        {
            Card total[7];

            total[0] = players[i].hole[0];
            total[1] = players[i].hole[1];

            for (int j = 0; j < boardSize; j++){
                total[j + 2] = board[j];
            }
            players[i].handRank = Evaluator::evaluate(total, boardSize + 2);
            players[i].highValue = Evaluator::handValue(total, boardSize + 2);

            cout << "Hand: ";
            Evaluator::printHandName(players[i].handRank);

            double prob = getProbability(players[i], board, boardSize, n);

            cout << " | Win Probability: " << prob << "%\n\n";
            if (i < n - 1)
                o << prob << ",";
            else
                o << prob << "]\n}";

            if (players[i].handRank > best)
            {
                best = players[i].handRank;
                leader = i;
            }
        }
        cout << "Current Leader: Player " << leader + 1 << "\n"; 
    }
    else{
        for (int i = 0; i < n; i++)
        {
            Card total[7];

            total[0] = players[i].hole[0];
            total[1] = players[i].hole[1];

            for (int j = 0; j < boardSize; j++)
                total[j + 2] = board[j];
            players[i].handRank = Evaluator::evaluate(total, boardSize + 2);
            players[i].highValue = Evaluator::handValue(total, boardSize + 2);      
        }
        int max = -1;
        for (int i = 0; i < n; i++)
        {
            if (players[i].handRank > max)
                max = players[i].handRank;
        }

        int bestHigh = -1;
        for (int i = 0; i < n; i++){    
            if (players[i].handRank == max && players[i].highValue > bestHigh)
                bestHigh = players[i].highValue;
        }
        int tieCount = 0;
        for (int i = 0; i < n; i++){
            if (players[i].handRank == max && players[i].highValue == bestHigh)
                tieCount++;
        }

        bool tie = (tieCount > 1);
        int leaders[6] = {0};

        if (tie)
            checkKicker(players, leaders, n, max, board);
        for (int i = 0; i < n; i++)
        {
            cout << "Hand: ";
            Evaluator::printHandName(players[i].handRank);

            double prob = 0;
            if (!tie && players[i].handRank == max){
                prob = 100;
            }
            else if (leaders[i] == 1 && tie){
                prob = 100;
            }

            cout << " | Win Probability: " << prob << "%\n\n";
            if (i < n - 1)
                o << prob << ",";
            else
                o << prob << "]\n}";
        }
        if (!tie){
            for (int i = 0; i < n; i++){
                if (players[i].handRank == max){
                    cout << "Current Leader: Player " << i + 1 << "\n";
                    leaders[i] = 1;
                }
                else{
                    leaders[i] = 0;
                }
            }
        }
        else{
            for (int i = 0; i < n; i++){
                if (leaders[i] == 1){
                    cout << "Current Leader: Player " << i + 1 << "\n";
                }
            }
        }
    }
    
}

void runPokerGame()
{
    Deck deck;
    deck.shuffleDeck();

    int n;
    do
    {   cout << "Enter number of players: ";
        cin >> n;
        if(n > 6 || n < 2)
            cout << "Invalid Number! "<< endl <<"Enter players between 2 and 6...." << endl;
    }
    while(n > 6 || n < 2);
    
    Player players[6];

    for (int i = 0; i < n; i++)
    {
        players[i].hole[0] = deck.drawCard();
        players[i].hole[1] = deck.drawCard();
    }

    Card board[5];
    ofstream wr("Poker.JSON");

    wr << "[\n  {\n    \"step\": 3,\n    \"community\": [";
    cout << "\n===== FLOP =====\n";
    for (int i = 0; i < 3; i++)
    {
        board[i] = deck.drawCard();
        printCard(board[i]);
        writeCard(wr, board[i]);

        cout << " ";
        if (i < 2)
            wr << ",";
        else
            wr << "],";
    }
    cout << "\n";

    evaluateRound(wr, players, n, board, 3);
    //system("pause");

    wr << ",  {\n    \"step\": 4,\n    \"community\": [";
    cout << "\n===== TURN =====\n";
    board[3] = deck.drawCard();

    for (int i = 0; i < 4; i++)
    {
        printCard(board[i]);
        writeCard(wr, board[i]);

        cout << " ";
        if (i < 3)
            wr << ",";
        else
            wr << "],";
    }
    cout << "\n";

    evaluateRound(wr, players, n, board, 4);
    //system("pause");

    wr << ",  {\n    \"step\": 5,\n    \"community\": [";
    cout << "\n===== RIVER =====\n";
    board[4] = deck.drawCard();

    for (int i = 0; i < 5; i++)
    {
        printCard(board[i]);
        writeCard(wr, board[i]);

        cout << " ";
        if (i < 4)
            wr << ",";
        else
            wr << "],";
    }
    cout << "\n";

    evaluateRound(wr, players, n, board, 5);
    //system("pause");

    cout << "\n===== FINAL RESULT =====\n";

    int bestValue = -1;
    int bestRank = -1;
    int winner = -1;

    for (int i = 0; i < n; i++)
    {
        if (players[i].handRank > bestRank && players[i].highValue > bestValue)
        {
            bestValue = players[i].highValue;
            bestRank = players[i].handRank;
            winner = i;
        }
    }
    bool tie = false;
    int leaders[6] = {0};

    for (int i = 0; i < n; i++){
        if (players[i].handRank == bestRank && i != winner && players[i].highValue == bestValue)
            tie = true;
    }

    if (tie)
        checkKicker(players, leaders, n, bestRank, board);

    for (int i = 0; i < n; i++){
        if (leaders[i] == 1)
            cout << "Winner: Player " << i + 1 << "\n";
    }
    wr << "]";
    wr.close();
}

int main()
{
    runPokerGame();
    return 0;
}