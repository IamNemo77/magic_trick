#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

int suitToValue(char suit);

class Card {
private:
    char suit;       // C, H, D, S
    string rank;     // A, 2–10, J, Q, K

public:
    class InvalidCard {};
    class DuplicateCard {};

    Card() {
        this->suit = 'A';
        this->rank = "A";
    }

    Card(char suit, string rank) {
        this->suit = suit;
        this->rank = rank;
    }

    Card(Card& card) {
        this->suit = card.suit;
        this->rank = card.rank;
    }

    char getSuit() {
        return this->suit;
    }

    int getRankValue() {
        if (this->rank == "A" || this->rank == "a") return 1;
        if (this->rank == "J" || this->rank == "j") return 11;
        if (this->rank == "Q" || this->rank == "q") return 12;
        if (this->rank == "K" || this->rank == "k") return 13;
        if (rank.size() == 1 && isalpha(rank[0])) {
            return 0;
        }
        return stoi(this->rank);
    }

    bool operator<(Card& other) {
        if (this->getRankValue() != other.getRankValue())
            return this->getRankValue() < other.getRankValue();

        return (suitToValue(this->suit) < suitToValue(other.suit));
    }

    bool operator>(Card& other) {
        if (this->getRankValue() != other.getRankValue())
            return this->getRankValue() > other.getRankValue();

        return (suitToValue(this->suit) > suitToValue(other.suit));
    }

    bool operator==(Card& other) {
        return (this->suit == other.suit && this->getRankValue() == other.getRankValue());
    }
};

void inputCard(Card* cards[4], int index) {
    char suitInput;
    string rankInput;

    cout << "Enter suit \n C - Clubs \n H - Hearts \n D - Diamonds \n S - Spades \n Suit = ";
    cin >> suitInput;
    suitInput = toupper(suitInput);

    cout << "Enter rank (A, 2–10, J, Q, K) = ";
    cin >> rankInput;

    Card tempCard(suitInput, rankInput);
    int value = tempCard.getRankValue();

    if ((suitInput == 'C' || suitInput == 'H' || suitInput == 'S' || suitInput == 'D') && (value >= 1 && value <= 13)) {
        for (int i = 0; i < index; i++) {
            if (*cards[i] == tempCard) {
                throw Card::DuplicateCard();
            }
        }
        *(cards[index]) = tempCard;
    } else {
        throw Card::InvalidCard();
    }
}

int suitToValue(char suit) {
    switch (suit) {
    case 'C': return 0;
    case 'H': return 1;
    case 'S': return 2;
    case 'D': return 3;
    default: return 0;
    }
}

int permutationCode(int smallest, int middle, int largest) {
    if (smallest == 1 && middle == 2 && largest == 3) return 1;
    if (smallest == 1 && middle == 3 && largest == 2) return 2;
    if (smallest == 2 && middle == 1 && largest == 3) return 3;
    if (smallest == 3 && middle == 1 && largest == 2) return 4;
    if (smallest == 2 && middle == 3 && largest == 1) return 5;
    if (smallest == 3 && middle == 2 && largest == 1) return 6;
    return 0;
}

string valueToRank(int value) {
    switch (value) {
    case 1:  return "A";
    case 11: return "J";
    case 12: return "Q";
    case 13: return "K";
    default: return to_string(value);
    }
}

int main() {
    Card* cards[4];

    for (int i = 0; i < 4; i++) {
        try {
            cards[i] = new Card();
            inputCard(cards, i);
        }
        catch (Card::InvalidCard) {
            cout << "Invalid card! Try again.\n";
            i--;
            continue;
        }
        catch (Card::DuplicateCard) {
            cout << "This card was already picked!\n";
            i--;
            continue;
        }
    }

    int smallest = 0, middle = 0, largest = 0;

    if (*cards[1] < *cards[2]) {
        smallest = 1;
        if (*cards[1] < *cards[3]) {
            if (*cards[3] > *cards[2]) {
                largest = 3;
                middle = 2;
            } else {
                largest = 2;
                middle = 3;
            }
        } else {
            smallest = 3;
            middle = 1;
            largest = 2;
        }
    } else {
        smallest = 2;
        if (*cards[2] < *cards[3]) {
            if (*cards[1] > *cards[3]) {
                largest = 1;
                middle = 3;
            } else {
                largest = 3;
                middle = 1;
            }
        } else {
            smallest = 3;
            middle = 2;
            largest = 1;
        }
    }

    int hops = permutationCode(smallest, middle, largest);

    char hiddenSuit = cards[0]->getSuit();
    int hiddenValue = cards[0]->getRankValue() + hops;
    if (hiddenValue > 13) hiddenValue -= 13;

    cout << "Hidden card is " << hiddenSuit << " " << valueToRank(hiddenValue) << endl;

    return 0;
}

