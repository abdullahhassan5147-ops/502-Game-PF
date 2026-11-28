#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <iomanip>
#include <string>
#include <ctime>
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
void printCard(int card, int borderColor, int row);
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
        cout << "\xE2\x99\xA0";
    else if (suit == HEARTS)
        cout << "\xE2\x99\xA5";
    else if (suit == DIAMONDS)
        cout << "\xE2\x99\xA6";
    else
        cout << "\xE2\x99\xA3";
}
void printPadding(int card) {
    if (getValue(card) == 9)
        cout << " |";
    else
        cout << "  |";
}
void printCard(int card, int borderColor, int row) {
    setColor(borderColor, BLACK);
    if (row == 1) {
        cout << " | ";
        printValue(card);
        if (getSuit(card) == HEARTS || getSuit(card) == DIAMONDS)
            setColor(LIGHT_RED, BLACK);
        printSuit(card);
        setColor(borderColor, BLACK);
        printPadding(card);
    } else {
        cout << " +-----+";
    }
    setColor(WHITE, BLACK);
}
void createDeck(int deck[], int &deckSize) {
    deckSize = DECK_SIZE;
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i] = i;
    }
}
void shuffleDeck(int deck[], int deckSize) {
    for (int i = deckSize - 1; i > 0; i--) {
        int x = rand() % (i + 1);
        int temp = deck[i];
        deck[i] = deck[x];
        deck[x] = temp;
    }
}
int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize) {
    if (deckSize == 0) {
        if (discardSize == 0) {
            return -1;
        }
        for (int i = 0; i < discardSize; i++) {
            deck[i] = discardPile[i];
        }
        deckSize = discardSize;
        discardSize = 0;
        shuffleDeck(deck, deckSize);
    }
    deckSize--;
    return deck[deckSize];
}
bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip) {
    if (topCard == -1) {
        return true;
    }
    if (pendingDraw > 0) {
        if (getValue(topCard) == TWO) {
            return getValue(card) == TWO;
        } else {
            return getValue(card) == ACE;
        }
    }
    if (pendingSkip) {
        return getValue(card) == EIGHT;
    }
    if (getValue(card) == JACK || card == SEVEN_OF_HEARTS) {
        return true;
    }
    if (demandSuit != NO_DEMAND) {
        return getSuit(card) == demandSuit;
    }
    if (getSuit(card) == getSuit(topCard)) {
        return true;
    }
    if (getValue(card) == getValue(topCard)) {
        return true;
    }
    return false;
}
void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit) {
    int value = getValue(card);
    pendingSkip = value == EIGHT;
    demandSuit = NO_DEMAND;
    if (value == TWO) {
        pendingDraw += 2;
    } else if (card == ACE_OF_SPADES || (value == ACE && pendingDraw == 5)) {
        pendingDraw = 5;
    } else {
        pendingDraw = 0;
    }
    if (value == JACK) {
        demandSuit = chosenSuit;
    }
}
int getCardPoints(int card) {
    int value = getValue(card);
    if (card == SEVEN_OF_HEARTS || card == ACE_OF_SPADES)
        return 100;
    if (value == TWO || value == EIGHT || value == JACK)
        return 30;
    if (value == ACE)
        return 20;
    if (value == 9 || value == 11 || value == 12)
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
    int choice;
    while (true) {
        if (cin >> choice && choice >= low && choice <= high) {
            return choice;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        setColor(LIGHT_RED, BLACK);
        cout << "Invalid choice. Please enter a number between "
             << low << " and " << high << ": ";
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
string Chooseplayer1name() {
    string player;
    cout << "Enter name for Player 1 (one word): ";
    cin >> player;
    return player;
}
string Chooseplayer2name(string player1name) {
    string player;
    cout << "Enter name for Player 2 (one word): ";
    cin >> player;
    while (player == player1name) {
        setColor(LIGHT_RED, BLACK);
        cout << "That name is already taken.";
        setColor(WHITE, BLACK);
        cout << " Enter a different name: ";
        cin >> player;
    }
    return player;
}
int Choseplayer1color(string player1name) {
    cout << "Choose a color for " << player1name << " :\n";
    setColor(BLUE, BLACK);
    cout << "1.Blue ";
    setColor(CYAN, BLACK);
    cout << "2.Cyan ";
    setColor(MAGENTA, BLACK);
    cout << "3.Magenta ";
    setColor(YELLOW, BLACK);
    cout << "4.Yellow\n";
    setColor(WHITE, BLACK);
    cout << "Enter your choice(1-4): ";
    int pc = readChoice(1, 4);
    cout << "\n";
    return pc;
}
int Choseplayer2color(string player2name, int player1color) {
    cout << "Choose a color for " << player2name << " :\n";
    if (player1color == BLUE) {
        setColor(GREY, BLACK);
        cout << "1.Blue(taken) ";
    } else {
        setColor(BLUE, BLACK);
        cout << "1.Blue ";
    }
    if (player1color == CYAN) {
        setColor(GREY, BLACK);
        cout << "2.Cyan(taken) ";
    } else {
        setColor(CYAN, BLACK);
        cout << "2.Cyan ";
    }
    if (player1color == MAGENTA) {
        setColor(GREY, BLACK);
        cout << "3.Magenta(taken) ";
    } else {
        setColor(MAGENTA, BLACK);
        cout << "3.Magenta ";
    }
    if (player1color == YELLOW) {
        setColor(GREY, BLACK);
        cout << "4.Yellow(taken) ";
    } else {
        setColor(YELLOW, BLACK);
        cout << "4.Yellow";
    }
    setColor(WHITE, BLACK);
    cout << "\n";
    cout << "Enter your choice(1-4): ";
    int pc = readChoice(1, 4);
    while ((pc == 1 && player1color == BLUE) || (pc == 2 && player1color == CYAN) || (pc == 3 && player1color == MAGENTA) || (pc == 4 && player1color == YELLOW)) {
        setColor(LIGHT_RED, BLACK);
        cout << "That colour is already taken. ";
        setColor(WHITE, BLACK);
        cout << "Enter a different choice: ";
        pc = readChoice(1, 4);
    }
    return pc;
}
int getPlayerColor(int colorChoice) {
    if (colorChoice == 1) {
        return BLUE;
    } else if (colorChoice == 2) {
        return CYAN;
    } else if (colorChoice == 3) {
        return MAGENTA;
    } else {
        return YELLOW;
    }
}
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer) {
    names[0] = Chooseplayer1name();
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
    cin.ignore(10000, '\n');
    cin.get();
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
    cout << "A\xE2\x99\xA0: Play any Ace to pass on the 5-card penalty, or press 0 to draw it.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "6. ";
    setColor(WHITE, BLACK);
    cout << "8: Play another 8 to pass the skip back, or press 0 to accept it.\n";
    setColor(LIGHT_RED, BLACK);
    cout << "7. ";
    setColor(WHITE, BLACK);
    cout << "7\xE2\x99\xA5: Wins the round immediately. It and J are wild unless a penalty or skip is waiting.\n";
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
    cin.ignore(10000, '\n');
    cin.get();
    clearScreen();
}
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer) {
    cout << "==========================================================\n";
    cout << "  502 CARD GAME                            ROUND " << roundNumber << "\n";
    cout << "==========================================================\n";
    cout << left << setw(4) << "" << setw(18) << "Player" << setw(12) << "Total" << "Cards in hand\n";
    cout << "----------------------------------------------------------\n";
    for (int i = 0; i < 2; i++) {
        cout << left << setw(4) << ((currentPlayer == i) ? ">>" : "");
        setColor(colors[i], BLACK);
        cout << left << setw(18) << names[i];
        setColor(WHITE, BLACK);
        cout << left << setw(12) << totals[i] << handSize[i] << "\n";
    }
    cout << "==========================================================\n";
}
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit) {
    cout << "Draw Pile: " << deckSize << " cards       Top Card:\n\n";
    for (int row = 0; row < 3; row++) {
        cout << setw(30) << "";
        printCard(topCard, WHITE, row);
        cout << "\n";
    }
    if (pendingDraw > 0) {
        cout << "Draw penalty: " << pendingDraw << " cards. Counter with "
             << (getValue(topCard) == TWO ? "a 2" : "an Ace") << ".\n";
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
    for (int row = 0; row < 3; row++) {
        for (int i = 0; i < handSize; i++) {
            if (legal[i])
                printCard(hand[i], LIGHT_GREEN, row);
            else
                printCard(hand[i], GREY, row);
        }
        cout << '\n';
    }
    for (int i = 0; i < handSize; i++) {
        cout << right << setw(4) << "[" << i + 1 << left << setw(3) << "]";
    }
    cout << "\n";
}
void showLeaderboard() {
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
            cout << names[currentPlayer] << ", choose the next suit (1.Spades 2.Hearts 3.Diamonds 4.Clubs): ";
            chosenSuit = readChoice(1, 4) - 1;
            cin.ignore(10000, '\n');
            currentPlayer = 1 - currentPlayer;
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
            if (!pendingSkip || canPlay) {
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
                cout << "Choose a card (0 to " << (pendingSkip ? "accept the skip" : "draw")
                     << ", 1-" << handSize[currentPlayer] << "): ";
                card = readChoice(0, handSize[currentPlayer]);
                while (card != DRAW && !legal[card - 1]) {
                    setColor(LIGHT_RED, BLACK);
                    cout << "You cannot play that card. Choose a green card or 0: ";
                    setColor(WHITE, BLACK);
                    card = readChoice(0, handSize[currentPlayer]);
                }
                cin.ignore(10000, '\n');
            }
            if (card == DRAW) {
                if (pendingSkip) {
                    pendingSkip = false;
                    cout << names[currentPlayer] << " was skipped.\n";
                } else {
                    int count = pendingDraw > 0 ? pendingDraw : 1;
                    int drawn = drawIntoHand(hands[currentPlayer], handSize[currentPlayer], count,
                                             deck, decksize, discardPile, discardSize);
                    cout << names[currentPlayer] << " drew " << drawn
                         << (drawn == 1 ? " card.\n" : " cards.\n");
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
                    cout << "Choose the next suit (1.Spades 2.Hearts 3.Diamonds 4.Clubs): ";
                    chosenSuit = readChoice(1, 4) - 1;
                    cin.ignore(10000, '\n');
                }
                applyCardEffect(topcard, chosenSuit, pendingDraw, pendingSkip, demandSuit);
                if (handSize[currentPlayer] == 0 || topcard == SEVEN_OF_HEARTS) {
                    roundWinner = currentPlayer;
                    if (pendingDraw > 0) {
                        int otherPlayer = 1 - currentPlayer;
                        int drawn = drawIntoHand(hands[otherPlayer], handSize[otherPlayer], pendingDraw,
                                                 deck, decksize, discardPile, discardSize);
                        cout << names[otherPlayer] << " drew " << drawn
                             << (drawn == 1 ? " card" : " cards") << " before scoring.\n";
                        pendingDraw = 0;
                    }
                    break;
                }
            }
            currentPlayer = 1 - currentPlayer;
            cout << "Press Enter for the next turn...";
            cin.get();
        }
        int roundLoser = 1 - roundWinner;
        int penaltyPoints = 0;
        for (int i = 0; i < handSize[roundLoser]; i++) {
            penaltyPoints += getCardPoints(hands[roundLoser][i]);
        }
        totals[roundLoser] += penaltyPoints;
        cout << names[roundWinner] << " wins round " << Round << "!\n";
        cout << names[roundLoser] << " adds " << penaltyPoints << " penalty points.\n";
        showScoreboard(names, colors, totals, handSize, Round, -1);
        if (totals[roundLoser] >= LIMIT) {
            cout << names[roundWinner] << " wins the game!\n";
            cout << "1st: " << names[roundWinner] << " (" << totals[roundWinner] << " points)\n";
            cout << "2nd: " << names[roundLoser] << " (" << totals[roundLoser] << " points)\n";
        } else {
            currentPlayer = roundWinner;
            Round++;
            cout << "Press Enter to start round " << Round << "...";
            cin.get();
        }
    }
    cout << "Press Enter to return to the main menu...";
    cin.get();
}
int main() {
    srand(time(0));
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    bool running = true;
    while (running) {
        clearScreen();
        output_main_screen();
        cout << "Enter your choice (1-4): ";
        int choice = readChoice(1, 4);
        if (choice == 1) {
            int playingtype = chooseplayingtype();
            bool vsComputer = (playingtype == 2);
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