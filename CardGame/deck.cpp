#include "deck.h"
#include "Card.h"
#include <random>
#include <algorithm>

Deck::Deck(){

}

void Deck::createDeck(){
    pack.clear();
    vector<string> suits = {"Clubs", "Diamonds", "Hearts", "Spades"};
    vector<int> values = {1,2,3,4,5,6,7,8,9,10,11,12,13};

    for (const string& suit : suits) {
        for (const int& value : values) {
            pack.emplace_back(suit, value);
        }
    }
};

void Deck::shuffle(){
    //Random number generator
    random_device rd;
    mt19937 g(rd());

    std::shuffle(pack.begin(), pack.end(), g);
};

Card Deck::dealCard(){
    if (pack.empty()) {
        throw std::runtime_error("No cards left to deal");
    }
    Card dealtCard = pack.front();
    pack.erase(pack.begin());
    return dealtCard;
};


