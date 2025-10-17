#include "hand.h"
#include <vector>
#include <string>
#include <algorithm>
#include <QVector>
#include <QString>
#include <QDebug>
#include <unordered_map>
using namespace std;

void Hand::dealHand(Deck& deck){
    if (deck.pack.size() < 5) {
        throw std::runtime_error("Not enough cards to deal a new hand.");
    }
    hand.clear();
    for(int i = 0; i < 5; i++){
        hand.push_back(deck.dealCard());
    }
    sortGroup();
}


void Hand::sortValue(){
    sort(hand.begin(), hand.end(), [](Card &a, Card &b) {
        return a.getValue() > b.getValue();
    });
}

//Sort by frequency first, then by value
bool Hand::handSort(Card& a, Card& b, unordered_map<int, int>& valueCount) {
    int freqA = valueCount.at(a.getValue());
    int freqB = valueCount.at(b.getValue());

    if (freqA != freqB) {
        return freqA > freqB;  //Sort by frequency in descending order
    } else {
        return a.getValue() > b.getValue();  //Sort by value
    }
}

void Hand::sortGroup(){
    //Count frequency of each card
    unordered_map<int, int> valueCount;
    for (Card& card : hand) {
        valueCount[card.getValue()]++;
    }

    //Sort capture the map
    sort(hand.begin(), hand.end(), [this, &valueCount](Card& a, Card& b) {
        return this->handSort(a, b, valueCount);
    });
}

QString Hand::getBest(){
    //Count occurrences of each card value and suit
    std::unordered_map<int, int> valueCount;
    std::unordered_map<std::string, int> suitCount;
    std::unordered_map<std::string, std::vector<int>> suitToValues;

    for (Card& card : hand) {
        valueCount[card.getValue()]++;
        suitCount[card.getSuit()]++;
        suitToValues[card.getSuit()].push_back(card.getValue());
    }

    //Does hand have a flush or straight flush
    bool flush = false;
    for (const auto& entry : suitCount) {
        if (entry.second >= 5) {
            flush = true;
            std::vector<int>& values = suitToValues[entry.first];
            if (containsStraight(values)) {
                return "stfl";
            }
        }
    }

    //Does hand have a straight
    std::vector<int> allValues;
    for (const auto& entry : valueCount) {
        allValues.push_back(entry.first);
    }
    bool straight = containsStraight(allValues);

    //Other hand types
    int fourKind = 0, threeKind = 0, pairs = 0;
    for (const auto& entry : valueCount) {
        if (entry.second == 4) {
            fourKind++;
        } else if (entry.second == 3) {
            threeKind++;
        } else if (entry.second == 2) {
            pairs++;
        }
    }

    if (fourKind > 0) {
        return "four";
    } else if (threeKind > 0 && pairs > 0) {
        return "full";
    } else if (flush) {
        return "flsh";
    } else if (straight) {
        return "strt";
    } else if (threeKind > 0) {
        return "trio";
    } else if (pairs > 1) {
        return "twop";
    } else if (pairs == 1) {
        return "pair";
    } else {
        return "high";
    }
}

//For computer swaps
void Hand::findBestSwap(Deck& deck) {
    qDebug() << "Starting findBestSwap";
    QVector<Card> originalDeck = deck.pack;  //Original deck
    QVector<Card> originalHand = hand;       //Original hand

    int bestScore = scoreHand();
    QVector<int> bestSwap;

    //All combinations of indices to swap from 1 to 5
    for (int count = 1; count <= hand.size(); ++count) {
        QVector<int> indices(hand.size());
        std::iota(indices.begin(), indices.end(), 0);

        do {
            QVector<int> currentSwap(indices.mid(0, count));
            swapCard(currentSwap, deck);
            int currentScore = scoreHand();
            qDebug() << "Swapped indices:" << currentSwap << "Score:" << currentScore;

            if (currentScore > bestScore) {
                bestScore = currentScore;
                bestSwap = currentSwap;
            }

            //Restore original hand and deck
            hand = originalHand;
            deck.pack = originalDeck;

        } while (std::next_permutation(indices.begin(), indices.end()));
    }

    qDebug() << "Best swap found:" << bestSwap << "with score:" << bestScore;
    if (!bestSwap.isEmpty()) {
        swapCard(bestSwap, deck);
    }

    qDebug() << "Completed findBestSwap";
}



int Hand::scoreHand() {
    QString result = getBest();
    if (result == "stfl") return 9;
    if (result == "four") return 8;
    if (result == "full") return 7;
    if (result == "flsh") return 6;
    if (result == "strt") return 5;
    if (result == "trio") return 4;
    if (result == "twop") return 3;
    if (result == "pair") return 2;
    return 1;  // "high"
}


//To show to player
QString Hand::bestName(QString hand){
    if(hand == "stfl"){
        return "Straight Flush";
    }else if(hand == "four"){
        return "Four of a Kind";
    }else if(hand == "full"){
        return "Full House";
    }else if(hand == "flsh"){
        return "Flush";
    }else if(hand == "strt"){
        return "Straight";
    }else if(hand == "trio"){
        return "Three of a Kind";
    }else if(hand == "twop"){
        return "Two Pair";
    }else if(hand == "pair"){
        return "Pair";
    }else{
        return "High Card, " + highestCard();
    }
}

//Compares heights of hands when they are equal
QString Hand::highestCard(){
    int high = 0;
    vector<QString> cards = {"Ace", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"};
    for(Card card : hand){
        if(card.getValue() > high){
            high = card.getValue();
        }
    }
    return cards[high];
}

void Hand::setHand(const QVector<int>& cards){
    hand.clear();
    for(int card : cards){
        int suitNum = 0;
        string suit = "";
        while(card > 100){
            card -= 100;
            suitNum++;
        }
        if(suitNum == 1){
            suit = "Clubs";
        }else if(suitNum == 2){
            suit = "Diamonds";
        }else if(suitNum == 3){
            suit = "Hearts";
        }else if(suitNum == 4){
            suit = "Spades";
        }

        hand.emplace_back(suit, card);
    }
}

QVector<Card> Hand::getHand(){
    return hand;
}

void Hand::swapCard(const QVector<int>& cards, Deck& deck) {
    QVector<Card> discardedCards;

    for (int index : cards) {
        int cardPosition = index - 1;
        if (cardPosition >= 0 && cardPosition < hand.size()) {
            discardedCards.push_back(hand[cardPosition]);
            hand[cardPosition] = deck.dealCard();
        }
    }

    for (const Card& discarded : discardedCards) {
        deck.pack.push_back(discarded);
    }
    deck.shuffle();
}

