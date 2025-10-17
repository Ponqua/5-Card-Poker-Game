#ifndef DECK_H
#define DECK_H
#include <QVector>
#include "Card.h"

class Deck{
public:
    QVector<Card> pack;
    void createDeck(void);
    void shuffle(void);
    Card dealCard();
    Deck();

};

#endif // DECK_H
