#ifndef CARD_H
#define CARD_H
#include <QString>
#include <QPixmap>
#include <string>
using namespace std;

class Card{

    string suit;
    int value;
public:
    QPixmap image;
    Card(string suit, int value);
    string getSuit(void);
    int getValue(void);
    string getName(void);
    int getNumber(void);
    string getFilePath(void);

};


#endif // CARD_H
