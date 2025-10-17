#ifndef HAND_H
#define HAND_H
#include <vector>
#include <unordered_map>
#include <QVector>
#include <QString>
#include "Card.h"
#include "deck.h"

class Hand{
    QVector<Card> hand;
    bool containsStraight(const vector<int>& values) const {
        if (values.size() < 5) {
            return false;  // Not enough cards for a straight
        }

        vector<int> sortedValues = values;
        sort(sortedValues.begin(), sortedValues.end());

        // Check for consecutive values
        for (size_t i = 1; i < sortedValues.size(); ++i) {
            if (sortedValues[i] != sortedValues[i - 1] + 1) {
                return false;
            }
        }

        return true;
    }
public:
    QVector<int> swaps = {};
    void dealHand(Deck& deck);
    void sortValue(void);
    bool handSort(Card& card, Card& card2, unordered_map<int, int>& valueCount);
    void sortGroup(void);
    QString highestCard(void);
    QString getBest(void);
    QString bestName(QString hand);
    void setHand(const QVector<int>& cardValues);
    QVector<Card> getHand(void);
    void swapCard(const QVector<int>& cards, Deck& deck);
    void findBestSwap(Deck& deck);
    int scoreHand(void);


};



#endif // HAND_H
