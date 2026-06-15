#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <math.h>
#include <cctype>
#include <string>
using namespace std;

enum Shape { C = 0, H, S, D }; // C - Clubs, H - Hearts, S - Spades, D - Diamonds

class Card {
protected:
    string rank;
    char suit;

public:
    Card() : rank("A"), suit('A') {};
    class pickedCard {};
    class wrongCard {};

    void showCard() {
        switch (this->getRankValue()) {
        case 1:
            cout << this->suit << " A" << endl;
            break;
        case 11:
            cout << this->suit << " J" << endl;
            break;
        case 12:
            cout << this->suit << " Q" << endl;
            break;
        case 13:
            cout << this->suit << " K" << endl;
            break;
        default:
            cout << this->suit << " " << this->rank << endl;
            break;
        }
    }

    int getRankValue() {
        if (this->rank == "A" || this->rank == "a") return 1;
        if (this->rank == "J" || this->rank == "j") return 11;
        if (this->rank == "Q" || this->rank == "q") return 12;
        if (this->rank == "K" || this->rank == "k") return 13;
        if (rank.size() == 1 && isalpha(rank[0])) return 0;
        return stoi(rank);
    }

    char getSuit() const {
        return this->suit;
    }

    bool operator==(Card& card) {
        return (this->getRankValue() == card.getRankValue() && this->suit == card.suit);
    }

    void setRank(string num) {
        this->rank = num;
    }
    void setSuit(char suitChar) {
        this->suit = suitChar;
    }
};

class Heart : public Card {
public:
    Heart() {
        this->suit = 'H';
        this->rank = "A";
    }
    Heart(Heart& card) {
        this->suit = card.suit;
        this->rank = card.rank;
    }
};

class Clubs : public Card {
public:
    Clubs() {
        this->rank = "A";
        this->suit = 'C';
    }
    Clubs(Clubs& card) {
        this->suit = card.suit;
        this->rank = card.rank;
    }
};

class Diamonds : public Card {
public:
    Diamonds() {
        this->rank = "A";
        this->suit = 'D';
    }
    Diamonds(Diamonds& card) {
        this->suit = card.suit;
        this->rank = card.rank;
    }
};

class Spades : public Card {
public:
    Spades() {
        this->rank = "A";
        this->suit = 'S';
    }
    Spades(Spades& card) {
        this->suit = card.suit;
        this->rank = card.rank;
    }
};

int suitOrder(char suitChar) {
    switch (suitChar) {
    case 'C': return 0;
    case 'H': return 1;
    case 'S': return 2;
    case 'D': return 3;
    }
    return -1;
}

void sortThreeCards(Card* cards[5]) {
    for (int i = 2; i < 4; i++) {
        int minPos = i;
        for (int j = i + 1; j < 5; j++) {
            int suit1 = suitOrder(cards[j]->getSuit());
            int suit2 = suitOrder(cards[minPos]->getSuit());
            if (cards[j]->getRankValue() < cards[minPos]->getRankValue()) {
                minPos = j;
            }
            else if (cards[j]->getRankValue() == cards[minPos]->getRankValue() && suit1 < suit2) {
                minPos = j;
            }
        }
        swap(cards[i], cards[minPos]);
    }
}

void arrangeCardsByHops(int hops, Card** cards, Card* lowCard, Card* midCard, Card* highCard) {
    switch (hops) {
    case 1: cards[2] = lowCard; cards[3] = midCard; cards[4] = highCard; break;
    case 2: cards[2] = lowCard; cards[3] = highCard; cards[4] = midCard; break;
    case 3: cards[2] = midCard; cards[3] = lowCard; cards[4] = highCard; break;
    case 4: cards[2] = midCard; cards[3] = highCard; cards[4] = lowCard; break;
    case 5: cards[2] = highCard; cards[3] = lowCard; cards[4] = midCard; break;
    case 6: cards[2] = highCard; cards[3] = midCard; cards[4] = lowCard; break;
    }
}

void createCard(string rank, char suit, Card* cards[5], int index) {
    Card temp;
    temp.setRank(rank);
    temp.setSuit(suit);

    int rankValue = temp.getRankValue();
    if ((suit == 'C' || suit == 'H' || suit == 'S' || suit == 'D') && (rankValue >= 1 && rankValue <= 13)) {
        for (int i = 0; i < index; i++) {
            if (*cards[i] == temp) {
                throw Card::pickedCard();
            }
        }
        *(cards[index]) = temp;
    }
    else {
        throw Card::wrongCard();
    }
}

int main() {
    bool sameSuitFound = false;
    int firstSameIndex, secondSameIndex;
    char inputSuit;
    string inputRank;

    Card* deck[5];

    // Input 5 cards
    for (int i = 0; i < 5; i++) {
        cout << "Enter card suit \n C - Clubs \n H - Heart \n D - Diamond \n S - Spades \n Enter Letter = ";
        cin >> inputSuit;
        cout << "Enter rank (A,2..10,J,Q,K) = ";
        cin >> inputRank;

        inputSuit = toupper(inputSuit);

        try {
            switch (inputSuit) {
            case 'C': deck[i] = new Clubs(); createCard(inputRank, inputSuit, deck, i); break;
            case 'H': deck[i] = new Heart(); createCard(inputRank, inputSuit, deck, i); break;
            case 'D': deck[i] = new Diamonds(); createCard(inputRank, inputSuit, deck, i); break;
            case 'S': deck[i] = new Spades(); createCard(inputRank, inputSuit, deck, i); break;
            default: cout << "Invalid suit!" << endl; i--; continue;
            }
        }
        catch (Card::pickedCard) {
            cout << "That card was already picked!" << endl; i--; continue;
        }
        catch (Card::wrongCard) {
            cout << "Invalid card!" << endl; i--; continue;
        }
    }

    // Find two cards with same suit
    for (int i = 0; i < 5; i++) {
        firstSameIndex = i;
        for (int j = i + 1; j < 5; j++) {
            if (deck[i]->getSuit() == deck[j]->getSuit()) {
                secondSameIndex = j;
                sameSuitFound = true;
                break;
            }
        }
        if (sameSuitFound) break;
    }

    // Arrange hidden card and key card
    if (firstSameIndex == 0 && secondSameIndex == 1 && deck[0]->getRankValue() < deck[1]->getRankValue()) {
        swap(deck[0], deck[1]);
    }
    else if (deck[firstSameIndex]->getRankValue() > deck[secondSameIndex]->getRankValue()) {
        swap(deck[0], deck[firstSameIndex]);
        swap(deck[1], deck[secondSameIndex]);
    }
    else {
        swap(deck[1], deck[firstSameIndex]);
        swap(deck[0], deck[secondSameIndex]);
    }

    int hops = deck[0]->getRankValue() - deck[1]->getRankValue();
    if (hops > 6) {
        hops = 13 - hops;
        swap(deck[0], deck[1]);
    }

    // Sort last 3 cards (to identify low/mid/high)
    sortThreeCards(deck);

    Card* lowCard = deck[2];
    Card* midCard = deck[3];
    Card* highCard = deck[4];

    // Rearrange based on hops
    arrangeCardsByHops(hops, deck, lowCard, midCard, highCard);

    // Display cards
    for (int i = 0; i < 5; i++) {
        if (i == 0) cout << "Hidden card is = ";
        deck[i]->showCard();
    }

    return 0;
}

