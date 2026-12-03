#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <iomanip>
#include <string>
#include <ctime>
#include<fstream>
using namespace std;
const int BLACK = 0, WHITE = 7, GREY = 8, LIGHT_GREEN = 10, LIGHT_RED = 12;
const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14, BRIGHT_WHITE = 15;
const int PLAYERS = 2;
const int DECK_SIZE = 52;
const int START_CARDS = 7;
const int MAX_HAND = 52;
const int LIMIT = 502;
const int MAX_SCORES = 10;
const int SPADES = 0, HEARTS = 1, DIAMONDS = 2, CLUBS = 3;
const int ACE = 0, TWO = 1, SEVEN = 6, EIGHT = 7, JACK = 10;
const int ACE_OF_SPADES = 0, SEVEN_OF_HEARTS = 19;
const int NO_DEMAND = -1;
const int DRAW = 0;
void setColor(int textColor, int bgColor);
void clearScreen();
int getSuit(int card);
int getValue(int card);
void createDeck(int deck[], int &deckSize);
void shuffleDeck(int deck[], int deckSize);
int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize);
bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip);
void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit);
int getCardPoints(int card);
int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip);
int chooseComputerSuit(int hand[], int handSize);
int readChoice(int low, int high);
void showInstructions();
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer);
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer);
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit);
void printHand(int hand[], int handSize, bool legal[]);
void showLeaderboard();
void saveWinner(string winnerName, int winnerScore);
void playGame(bool vsComputer);
void printValue(int card);
void printSuit(int card);
void printPadding(int card);
void printCard(int card, int borderColor);
void dealcards(int player1hand[], int player2hand[], int &player1handsize, int &player2handsize, int deck[], int &decksize);
int chooseplayingtype();
string Chooseplayer1name();
string Chooseplayer2name(string player1name);
int Choseplayer1color(string player1name);
int Choseplayer2color(string player2name, int player1color);
int getPlayerColor(int colorChoice);
void output_main_screen();
void setColor(int textColor, int bgColor) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(console, (bgColor << 4) | textColor);
}
void clearScreen() {
    system("CLS");
}
int getSuit(int card) {
    return card / 13;
}
int getValue(int card) {
    return card % 13;
}
void printValue(int card) {
    int value = getValue(card);
    if (value == 0)
        cout << "A";
    else if (value == 10)
        cout << "J";
    else if (value == 11)
        cout << "Q";
    else if (value == 12)
        cout << "K";
    else
        cout << value + 1;
}
void printSuit(int card) {
    int suit = getSuit(card);
    if (suit == SPADES)
        cout << char(6);
    else if (suit == HEARTS)
        cout << char(3);
    else if (suit == DIAMONDS)
        cout << char(4);
    else
        cout << char(5);
}
void printPadding(int card) {
    if (getValue(card) == 9)
        cout << " |";
    else
        cout << "  |";
}
// The top card and each card in a hand use the same middle line.
void printCardMiddle(int card, int borderColor) {
    setColor(borderColor, BLACK);
    cout << " | ";
    printValue(card);
    if (getSuit(card) == HEARTS || getSuit(card) == DIAMONDS)
        setColor(LIGHT_RED, BLACK);
    printSuit(card);
    setColor(borderColor, BLACK);
    printPadding(card);
    setColor(WHITE, BLACK);
}
void printCard(int card, int borderColor) {
    setColor(borderColor, BLACK);
    cout << " +-----+\n";
    printCardMiddle(card, borderColor);
    setColor(borderColor, BLACK);
    cout << "\n +-----+\n";
    setColor(WHITE, BLACK);
}
void createDeck(int deck[], int &deckSize) //student 1
{
    deckSize=DECK_SIZE;
    for (int i=0;i < DECK_SIZE; i++) {// creating a deck array of 52
        deck[i] = i;
    }
}


void shuffleDeck(int deck[], int deckSize){//student 1
    int temp[MAX_HAND];// created a temporary array for shuffling
    for(int i=0;i<deckSize;i++){
        temp[i]=-67;
    }

    for(int i=0;i<deckSize;i++)  
    {
        
        int p=rand()%deckSize;
        while(temp[p]!=-67){//verifies if place empty until then keeps getting random values
            p=rand()%deckSize;
        }

        temp[p]=deck[i];
    }

    for(int i=0;i<deckSize;i++){
        deck[i]=temp[i];
    }
}


int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize) 
{ // student 1
    
    if (deckSize ==0) // checks if draw pile is empty
    {
        if (discardSize<=1) // 0 cards, or only the 1 active top card left
        {
            return -1;
        }

        int topcard=discardPile[discardSize - 1]; // saves the top card othe wise
        for (int i=0; i<discardSize-1;i++) // take all cards other than top card
        {
            deck[i]=discardPile[i];


        }


        deckSize =discardSize-1;
        discardPile[0] =topcard; // put the top card back as the only card in the discardPile
        discardSize = 1;

        shuffleDeck(deck, deckSize);
    }

    deckSize = deckSize - 1;
    return deck[deckSize];
}


bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip) //student1
{

    int suit=getSuit(card);//holds rhe suit of card
    int value=getValue(card);//holds the calue of card

    if (pendingDraw>0) //if draw for ppenalties are left
    {
        if (getValue(topCard)==TWO)
        {
            return value==TWO;//if top card is 2 only 2 legal
        }

        return value==ACE;//if ace of spade any ace goes on it
    }


    if (pendingSkip)// if skip is active only anotehr 8 can counter
        return value==EIGHT;

    if (value==JACK || card==SEVEN_OF_HEARTS)
        return true;//these cards alwasys legal

    if (demandSuit != NO_DEMAND)// if previous jack then demands a suit 
        return suit == demandSuit;

    return suit==getSuit(topCard) || value==getValue(topCard);//otehr wise either same suit is legal or same value

}




void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit) {
    int value = getValue(card);

    pendingSkip=false;// resets old skips or demand suit values
    demandSuit = NO_DEMAND;

    if (value == TWO) //updating values
    {
        pendingDraw =pendingDraw+2;
    } else if (card == ACE_OF_SPADES) 
    {
        pendingDraw=5;
    } else if (value == ACE && pendingDraw==5) 
    {
        pendingDraw=5;
    } else {
        pendingDraw = 0;
    }


    if (value==EIGHT) 
    {
        pendingSkip=true;
    }

    if (value==JACK) 
    {
        demandSuit=chosenSuit;
    }

}




int getCardPoints(int card) 
{//student 1
    int value=getValue(card);//getting the value of teh card

    if (card==SEVEN_OF_HEARTS || card==ACE_OF_SPADES)//just returning points dependinds on the card
        return 100;


    if (value==TWO || value==EIGHT || value==JACK)
        return 30;



    if (value==ACE)
        return 20;

    if (value== 9 || value ==11 || value== 12)
        return 10;


    return 5;
}


void dealcards(int player1hand[], int player2hand[], int &player1handsize, int &player2handsize, int deck[], int &decksize) {
    for (int i = 0; i < START_CARDS; i++) {
        player1hand[i] = deck[decksize - 1];
        decksize--;
        player2hand[i] = deck[decksize - 1];
        decksize--;
        player1handsize++;
        player2handsize++;
    }
}
int readChoice(int low, int high) {
    string input;
    int x = high;
    int hc = 0;

    while (x > 0) {
        x = x / 10;
        hc++;
    }

    int arr[hc];
    while (true) {
        bool valid = true;
        int num = 0;
        getline(std::cin, input);
        if (input.length() > hc) {
            valid = false;
        }
        if (valid) {
            for (int i = 0; i < input.length(); i++) {
                arr[i] = input[i] - '0';

                if (arr[i] < 0 || arr[i] > 9) {
                    valid = false;
                    break;
                }

                num = num * 10 + arr[i];
            }
        }
        if (valid && num >= low && num <= high) {
            return num;
        }
        setColor(LIGHT_RED, BLACK);
        cout << "Invalid input. Please enter between "<< low << " and " << high << ": ";
        setColor(WHITE, BLACK);
    }
}
int chooseplayingtype() {
    clearScreen();
    cout << "             START NEW GAME\n";
    cout << "--------------------------------------\n";
    cout << "1. ";
    setColor(LIGHT_RED, BLACK);
    cout << "Vs player (2 people share this computer)\n";
    setColor(WHITE, BLACK);
    cout << "2. ";
    setColor(LIGHT_RED, BLACK);
    cout << "Vs Computer (you against the computer)\n";
    setColor(WHITE, BLACK);
    cout << "Enter your choice(1-2): ";
    int playingType = readChoice(1, 2);
    cout << "\n";
    return playingType;
}
void waitForEnter() {
    string line;
    getline(cin, line);
}
string Chooseplayer1name() {
    string player;

    cout << "Enter name for Player 1: ";
    cin >> player;

    return player;
}

string Chooseplayer2name(string player1name) {
    string player;

    cout << "Enter name for Player 2: ";
    cin >> player;

    while (player == player1name) {
        cout << "Name already taken. Enter another: ";
        cin >> player;
    }

    return player;
}

void showColorChoices(string playerName, int takenColor) {
    cout << "Choose a color for " << playerName << ":\n";

    if (takenColor == BLUE) {
        setColor(GREY, BLACK);
        cout << "1. Blue (Taken) ";
    }
    else {
        setColor(BLUE, BLACK);
        cout << "1. Blue ";
    }

    if (takenColor == CYAN) {
        setColor(GREY, BLACK);
        cout << "2. Cyan (Taken) ";
    }
    else {
        setColor(CYAN, BLACK);
        cout << "2. Cyan ";
    }

    if (takenColor == MAGENTA) {
        setColor(GREY, BLACK);
        cout << "3. Magenta (Taken) ";
    }
    else {
        setColor(MAGENTA, BLACK);
        cout << "3. Magenta ";
    }

    if (takenColor == YELLOW) {
        setColor(GREY, BLACK);
        cout << "4. Yellow (Taken) ";
    }
    else {
        setColor(YELLOW, BLACK);
        cout << "4. Yellow ";
    }

    setColor(WHITE, BLACK);
    cout << "\nEnter your choice: ";
}

int Choseplayer1color(string player1name) {
    showColorChoices(player1name, BLACK);

    int pc = readChoice(1, 4);

    return pc;
}

int Choseplayer2color(string player2name, int player1color) {
    showColorChoices(player2name, player1color);

    int pc = readChoice(1, 4);

    while ((pc == 1 && player1color == BLUE) ||
           (pc == 2 && player1color == CYAN) ||
           (pc == 3 && player1color == MAGENTA) ||
           (pc == 4 && player1color == YELLOW)) {

        cout << "Color already taken. Choose another: ";
        pc = readChoice(1, 4);
    }

    return pc;
}

int getPlayerColor(int colorChoice) {
    if (colorChoice == 1) {
        return BLUE;
    }
    else if (colorChoice == 2) {
        return CYAN;
    }
    else if (colorChoice == 3) {
        return MAGENTA;
    }
    else {
        return YELLOW;
    }
}
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer) {
    names[0] = Chooseplayer1name();
    while (vsComputer && names[0] == "Computer") {
        cout << "That name is already taken.\n";
        names[0] = Chooseplayer1name();
    }
    colors[0] = getPlayerColor(Choseplayer1color(names[0]));
    isComputer[0] = false;
    if (vsComputer) {
        names[1] = "Computer";
        isComputer[1] = true;
        if (colors[0] == BLUE) {
            colors[1] = CYAN;
        } else {
            colors[1] = BLUE;
        }
    } else {
        names[1] = Chooseplayer2name(names[0]);
        colors[1] = getPlayerColor(Choseplayer2color(names[1], colors[0]));
        isComputer[1] = false;
    }
    cout << "Players ready: " << names[0] << " vs " << names[1]
         << ". Press Enter to deal";

    waitForEnter();
    clearScreen();
}
void output_main_screen() {
    cout << "======================================\n";
    cout << "       WELCOME TO 502 CARD GAME\n";
    cout << "======================================\n";
    cout << "               MAIN MENU\n";
    cout << "--------------------------------------\n";
    setColor(LIGHT_RED, BLACK);
    cout << "1. ";
    setColor(WHITE, BLACK);
    cout << "Start New Game\n";
    setColor(LIGHT_RED, BLACK);
    cout << "2. ";
    setColor(WHITE, BLACK);
    cout << "Instructions\n";
    setColor(LIGHT_RED, BLACK);
    cout << "3. ";
    setColor(WHITE, BLACK);
    cout << "View Leaderboard\n";
    setColor(LIGHT_RED, BLACK);
    cout << "4. ";
    setColor(WHITE, BLACK);
    cout << "EXIT\n";
    cout << "--------------------------------------\n";
}
void showInstructions() {
    clearScreen();
    cout << "--------------------------------------\n";
    cout << "            INSTRUCTIONS              \n";
    cout << "--------------------------------------\n";
    setColor(LIGHT_RED, BLACK);
    cout << "1. ";
    setColor(WHITE, BLACK);
    cout << "Each player gets 7 cards each round. Empty your hand to win the round.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "2. ";
    setColor(WHITE, BLACK);
    cout << "Match the top card by suit or value, or press 0 to draw and end your turn.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "3. ";
    setColor(WHITE, BLACK);
    cout << "J: Choose a suit. The demand stays until someone plays a card.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "4. ";
    setColor(WHITE, BLACK);
    cout << "2: Play another 2 to add 2 to the penalty, or press 0 to draw it.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "5. ";
    setColor(WHITE, BLACK);
    cout << "Ace of Spades: Play any Ace to pass on the 5-card penalty, or press 0 to draw it.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "6. ";
    setColor(WHITE, BLACK);
    cout << "8: Play another 8 to pass the skip back, or press 0 to accept it.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "7. ";
    setColor(WHITE, BLACK);
    cout << "7 of Hearts: Wins the round immediately. It and J are wild unless a penalty or skip is waiting.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "8. ";
    setColor(WHITE, BLACK);
    cout << "The loser scores the cards left in their hand. The winner starts the next round.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "9. ";
    setColor(WHITE, BLACK);
    cout << "Reach 502 points and you lose the game.\n";
    cout << "--------------------------------------\n";
    cout << "(Press Enter to return to the Main Menu...)";

    waitForEnter();
    clearScreen();
}
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer) {
    int nameWidth = 18;
    for (int i = 0; i < PLAYERS; i++) {
        int needed = names[i].length() + 2;
        if (needed > nameWidth) {
            nameWidth = needed;
        }
    }
    cout << "==========================================================\n";
    cout << "  502 CARD GAME                            ROUND " << roundNumber << "\n";
    cout << "==========================================================\n";
    cout << left << setw(4) << "" << setw(nameWidth) << "Player" << setw(12) << "Total" << "Cards in hand\n";
    cout << "----------------------------------------------------------\n";
    for (int i = 0; i < 2; i++) {
        if (currentPlayer == i) {
            cout << left << setw(4) << ">>";
        } else {
            cout << left << setw(4) << "";
        }
        setColor(colors[i], BLACK);
        cout << left << setw(nameWidth) << names[i];
        setColor(WHITE, BLACK);
        cout << left << setw(12) << totals[i] << handSize[i] << "\n";
    }
    cout << "==========================================================\n";
}
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit) {
    cout << "Draw Pile: " << deckSize << " cards       Top Card:\n\n";
    printCard(topCard, BRIGHT_WHITE);
    if (pendingDraw > 0) {
        cout << "Draw penalty: " << pendingDraw << " cards. ";
        if (getValue(topCard) == TWO) {
            cout << "Counter with a 2.\n";
        } else {
            cout << "Counter with an Ace.\n";
        }
    }
    if (pendingSkip) {
        cout << "Skip waiting. Counter with an 8.\n";
    }
    if (demandSuit != NO_DEMAND) {
        const string suitNames[4] = {"Spades", "Hearts", "Diamonds", "Clubs"};
        cout << "Demanded suit: " << suitNames[demandSuit] << "\n";
    }
}
void printHand(int hand[], int handSize, bool legal[]) {
    for (int start = 0; start < handSize; start += 10) {
        int end = start + 10;
        if (end > handSize)
            end = handSize;
        for (int row = 0; row < 3; row++) {
            for (int i = start; i < end; i++) {
                int color = GREY;
                if (legal[i])
                    color = LIGHT_GREEN;

                if (row == 1) {
                    printCardMiddle(hand[i], color);
                } else {
                    setColor(color, BLACK);
                    cout << " +-----+";
                    setColor(WHITE, BLACK);
                }
            }
            cout << '\n';
        }
        for (int i = start; i < end; i++) {
            cout << "  [" << i + 1 << "]";
            if (i + 1 < 10)
                cout << "   ";
            else
                cout << "  ";
        }
        cout << "\n";
    }
}
bool addHighScore(string names[], int scores[], int &count, string name, int score) {
    int position = 0;
    while (position < count && scores[position] <= score) {
        position++;
    }
    if (position == MAX_SCORES) {
        return false;
    }
    if (count < MAX_SCORES) {
        count++;
    }
    for (int i = count - 1; i > position; i--) {
        names[i] = names[i - 1];
        scores[i] = scores[i - 1];
    }
    names[position] = name;
    scores[position] = score;
    return true;
}

int loadHighScores(string names[], int scores[]) {
    ifstream file("highscores.txt");
    string name;
    int score;
    int count = 0;
    while (file >> name >> score) {
        if (score >= 0 && score < LIMIT) {
            addHighScore(names, scores, count, name, score);
        }
    }
    return count;
}

void saveWinner(string winnerName, int winnerScore) {
    string names[MAX_SCORES];
    int scores[MAX_SCORES];
    int count = loadHighScores(names, scores);
    if (!addHighScore(names, scores, count, winnerName, winnerScore)) {
        return;
    }

    ofstream file("highscores.txt");
    for (int i = 0; i < count; i++) {
        file << names[i] << ' ' << scores[i] << '\n';
    }
    file.close();
    if (!file) {
        cout << "Could not save highscores.txt.\n";
    }
}

void showLeaderboard() {
    clearScreen();
    string names[MAX_SCORES];
    int scores[MAX_SCORES];
    int count = loadHighScores(names, scores);

    cout << "============== LEADERBOARD ==============\n";
    if (count == 0) {
        cout << "No scores saved yet.\n";
    } else {
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". " << names[i] << " (" << scores[i] << " points)\n";
        }
    }
    cout << "\nPress Enter to return to the main menu...";
    waitForEnter();
}
int drawIntoHand(int hand[], int &handSize, int count, int deck[], int &deckSize, int discardPile[], int &discardSize) {
    int drawn = 0;
    while (drawn < count && handSize < MAX_HAND) {
        int card = drawCard(deck, deckSize, discardPile, discardSize);
        if (card == -1)
            break;
        hand[handSize] = card;
        handSize++;
        drawn++;
    }
    return drawn;
}

void playGame(bool vsComputer) {
    string names[PLAYERS];
    int colors[PLAYERS];
    bool isComputer[PLAYERS];
    int deck[DECK_SIZE];
    int hands[PLAYERS][MAX_HAND];
    int discardPile[DECK_SIZE];
    int totals[PLAYERS] = {0, 0};
    int Round = 1;
    int currentPlayer = 0;
    const string suitNames[4] = {"Spades", "Hearts", "Diamonds", "Clubs"};
    setupPlayers(names, colors, isComputer, vsComputer);
    while (totals[0] < LIMIT && totals[1] < LIMIT) {
        int handSize[PLAYERS] = {0, 0};
        int decksize;
        int discardSize = 0;
        int pendingDraw = 0;
        bool pendingSkip = false;
        int demandSuit = NO_DEMAND;
        int roundWinner = -1;
        createDeck(deck, decksize);
        shuffleDeck(deck, decksize);
        dealcards(hands[0], hands[1], handSize[0], handSize[1], deck, decksize);
        int topcard = drawCard(deck, decksize, discardPile, discardSize);
        int chosenSuit = NO_DEMAND;
        if (topcard == SEVEN_OF_HEARTS) {
            clearScreen();
            showScoreboard(names, colors, totals, handSize, Round, currentPlayer);
            showTopCard(topcard, decksize, pendingDraw, pendingSkip, demandSuit);
            int otherPlayer = 1 - currentPlayer;
            roundWinner = currentPlayer;
            if (totals[otherPlayer] < totals[currentPlayer]) {
                roundWinner = otherPlayer;
            }
            cout << "The starting 7 of Hearts ends the round.\n";
        } else if (getValue(topcard) == JACK) {
            clearScreen();
            showScoreboard(names, colors, totals, handSize, Round, currentPlayer);
            showTopCard(topcard, decksize, pendingDraw, pendingSkip, demandSuit);
            if (isComputer[currentPlayer]) {
                chosenSuit = chooseComputerSuit(hands[currentPlayer], handSize[currentPlayer]);
                cout << names[currentPlayer] << " chose " << suitNames[chosenSuit] << ".\n";
                cout << "Press Enter for the next turn...";
                waitForEnter();
            } else {
                cout << names[currentPlayer] << ", choose the next suit (1.Spades 2.Hearts 3.Diamonds 4.Clubs): ";
                chosenSuit = readChoice(1, 4) - 1;
            }

            if (currentPlayer == 0) {
                currentPlayer = 1;
            } else {
                currentPlayer = 0;
            }
            if (!vsComputer) {
                clearScreen();
                cout << "Pass the computer to " << names[currentPlayer] << ".\n";
                cout << "Press Enter when you are ready...";
                waitForEnter();
            }
        }
        applyCardEffect(topcard, chosenSuit, pendingDraw, pendingSkip, demandSuit);
        while (roundWinner == -1) {
            clearScreen();
            showScoreboard(names, colors, totals, handSize, Round, currentPlayer);
            showTopCard(topcard, decksize, pendingDraw, pendingSkip, demandSuit);
            bool legal[MAX_HAND];
            bool canPlay = false;
            for (int i = 0; i < handSize[currentPlayer]; i++) {
                legal[i] = isLegalCard(hands[currentPlayer][i], topcard, demandSuit, pendingDraw, pendingSkip);
                if (legal[i]) {
                    canPlay = true;
                }
            }
            int card = DRAW;
            if (isComputer[currentPlayer]) {
                card = chooseComputerCard(hands[currentPlayer], handSize[currentPlayer],
                                          topcard, demandSuit, pendingDraw, pendingSkip);
            } else if (!pendingSkip || canPlay) {
                cout << names[currentPlayer] << "'s hand (";
                setColor(LIGHT_GREEN, BLACK);
                cout << "green";
                setColor(WHITE, BLACK);
                cout << " = can play, ";
                setColor(GREY, BLACK);
                cout << "grey";
                setColor(WHITE, BLACK);
                cout << " = cannot play)\n";
                printHand(hands[currentPlayer], handSize[currentPlayer], legal);
                if (pendingSkip == true) {
                    cout << "Choose a card (0 to accept the skip, ";
                } else {
                    cout << "Choose a card (0 to draw, ";
                }
                cout << "1-" << handSize[currentPlayer] << "): ";
                card = readChoice(0, handSize[currentPlayer]);
                while (card != DRAW && !legal[card - 1]) {
                    setColor(LIGHT_RED, BLACK);
                    cout << "You cannot play that card. Choose a green card or 0: ";
                    setColor(WHITE, BLACK);
                    card = readChoice(0, handSize[currentPlayer]);
                }

            }
            clearScreen();
            if (card == DRAW) {
                if (pendingSkip) {
                    pendingSkip = false;
                    cout << names[currentPlayer] << " was skipped.\n";
                } else {
                    int count = 1;
                    if (pendingDraw > 0) {
                        count = pendingDraw;
                    }
                    int drawn = drawIntoHand(hands[currentPlayer], handSize[currentPlayer], count,deck, decksize, discardPile, discardSize);
                    cout << names[currentPlayer] << " drew " << drawn << " card(s).\n";
                    if (drawn < count) {
                        cout << "No cards left to draw.\n";
                    }
                    pendingDraw = 0;
                }
            } else {
                discardPile[discardSize] = topcard;
                discardSize++;
                topcard = hands[currentPlayer][card - 1];
                for (int i = card - 1; i < handSize[currentPlayer] - 1; i++) {
                    hands[currentPlayer][i] = hands[currentPlayer][i + 1];
                }
                handSize[currentPlayer]--;
                cout << names[currentPlayer] << " played ";
                printValue(topcard);
                printSuit(topcard);
                cout << ".\n";
                chosenSuit = NO_DEMAND;
                if (getValue(topcard) == JACK && handSize[currentPlayer] > 0) {
                    if (isComputer[currentPlayer]) {
                        chosenSuit = chooseComputerSuit(hands[currentPlayer], handSize[currentPlayer]);
                        cout << names[currentPlayer] << " chose " << suitNames[chosenSuit] << ".\n";
                    } else {
                        cout << "Choose the next suit (1.Spades 2.Hearts 3.Diamonds 4.Clubs): ";
                        chosenSuit = readChoice(1, 4) - 1;
                    }
                }
                applyCardEffect(topcard, chosenSuit, pendingDraw, pendingSkip, demandSuit);
                if (handSize[currentPlayer] == 0 || topcard == SEVEN_OF_HEARTS) {
                    roundWinner = currentPlayer;
                    if (pendingDraw > 0) {
                        int otherPlayer = 1 - currentPlayer;
                        int drawn = drawIntoHand(hands[otherPlayer], handSize[otherPlayer], pendingDraw,
                                                 deck, decksize, discardPile, discardSize);
                        cout << names[otherPlayer] << " drew " << drawn << " card(s) before scoring.\n";
                        pendingDraw = 0;
                    }
                    break;
                }
            }
            if (currentPlayer == 0) {
                currentPlayer = 1;
            } else {
                currentPlayer = 0;
            }
            if (!vsComputer) {
                cout << "Pass the computer to " << names[currentPlayer] << ".\n";
                cout << "Press Enter when you are ready...";
                waitForEnter();
            } else if (!isComputer[currentPlayer]) {
                cout << "Press Enter for the next turn...";
                waitForEnter();
            }
        }
        int roundLoser = 1 - roundWinner;
        int penaltyPoints = 0;
        for (int i = 0; i < handSize[roundLoser]; i++) {
            penaltyPoints += getCardPoints(hands[roundLoser][i]);
        }
        totals[roundLoser] += penaltyPoints;
        cout << "==========================================================\n";
        cout << "                  ROUND " << Round << " RESULT\n";
        cout << "==========================================================\n";
        setColor(colors[roundWinner], BLACK);
        cout << names[roundWinner];
        setColor(WHITE, BLACK);
        cout << " wins round " << Round << "!\n";
        cout << "Cards left in " << names[roundLoser] << "'s hand:\n";

        for (int start = 0; start < handSize[roundLoser]; start += 10) {
            int end = start + 10;
            if (end > handSize[roundLoser]) {
                end = handSize[roundLoser];
            }
            for (int i = start; i < end; i++) {
                cout << " +-----+";
            }
            cout << "\n";
            for (int i = start; i < end; i++) {
                printCardMiddle(hands[roundLoser][i], WHITE);
            }
            cout << "\n";
            for (int i = start; i < end; i++) {
                cout << " +-----+";
            }
            cout << "\n";
            for (int i = start; i < end; i++) {
                cout << right << setw(6) << getCardPoints(hands[roundLoser][i]) << "  ";
            }
            cout << "\n";
        }

        cout << "Penalty: ";
        for (int i = 0; i < handSize[roundLoser]; i++) {
            cout << getCardPoints(hands[roundLoser][i]);
            if (i < handSize[roundLoser] - 1) {
                cout << " + ";
            }
        }
        cout << " = " << penaltyPoints << " points\n\n";
        cout << left << setw(18) << "Player" << setw(14) << "This round" << "Total\n";
        for (int i = 0; i < PLAYERS; i++) {
            setColor(colors[i], BLACK);
            cout << left << setw(18) << names[i];
            setColor(WHITE, BLACK);
            if (i == roundLoser) {
                cout << setw(14) << penaltyPoints;
            } else {
                cout << setw(14) << 0;
            }
            cout << totals[i] << "\n";
        }
        cout << "==========================================================\n";
        if (totals[roundLoser] >= LIMIT) {
            cout << names[roundWinner] << " wins the game!\n";
            cout << "1st: " << names[roundWinner] << " (" << totals[roundWinner] << " points)\n";
            cout << "2nd: " << names[roundLoser] << " (" << totals[roundLoser] << " points)\n";
            if (!isComputer[roundWinner]) {
                saveWinner(names[roundWinner], totals[roundWinner]);
            }
        } else {
            currentPlayer = roundWinner;
            Round++;
            cout << "Press Enter to start round " << Round << "...";
            if (!vsComputer)
                cout << "\nPass the computer to " << names[currentPlayer] << ".";
            waitForEnter();
        }
    }
    cout << "Press Enter to return to the main menu...";
    waitForEnter();
}

int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip){
    int highpos=0;
    int pts=-67;

    for (int i=0;i<handSize;i++) {// checks full hand of computer
        if (isLegalCard(hand[i], topCard, demandSuit, pendingDraw, pendingSkip)) {//checks if card given is legal runs only when true returns
            if (hand[i]==SEVEN_OF_HEARTS) {//if legal and is seven of hearts returns its position
                return i+1;//+1 because of array
            }

            int pointz=getCardPoints(hand[i]);//other wise takes cards points
            if (pointz>pts) {//checks for biggest points card in hand
                pts =pointz;
                highpos=i+1;
            }
        }
    }
    return highpos;//returns position of card with most points
}


int chooseComputerSuit(int hand[], int handSize) {//(0=Spades, 1=Hearts, 2=Diamonds, 3=Clubs) returns the most suit in hand
    int spade=0;
    int heart=0;
    int diamond=0;
    int club=0;

    for (int i = 0; i < handSize; i++) {// checks number of cards of every suits
        int suit =getSuit(hand[i]);

        if (suit==SPADES) 
            spade++;
        else if (suit==HEARTS) 
            heart++;
        else if (suit==DIAMONDS) 
            diamond++;
        else if (suit==CLUBS)
            club++;
        
    }
    int mostsuit=SPADES;// assuming spade is highest and then finding the highest
    int count=spade;
    if (heart>count) 
    {
        count=heart;
        mostsuit=HEARTS;
    }
    if (diamond>count) 
    {
        count=diamond;
        mostsuit=DIAMONDS;
    }
    if (club>count) 
    {
        count=club;
        mostsuit=CLUBS;
    }



    return mostsuit;
}
int main() {
    srand(time(0));
    bool running = true;
    while (running) {
        clearScreen();
        output_main_screen();
        cout << "Enter your choice (1-4): ";
        int choice = readChoice(1, 4);
        if (choice == 1) {
            int playingtype = chooseplayingtype();
            bool vsComputer = false;
            if (playingtype == 2) {
                vsComputer = true;
            }
            playGame(vsComputer);
        } else if (choice == 2) {
            showInstructions();
        } else if (choice == 3) {
            showLeaderboard();
        } else if (choice == 4) {
            running = false;
        }
    }
    setColor(WHITE, BLACK);
    return 0;
}