#include <vector>
#include <QPixmap>
#include <QString>
#include "imagerepository.h"
#include "Card.h"
#include <QCoreApplication>
#include <QDir>
using namespace std;

string Card::getSuit(){return suit;}
int Card::getValue(){return value;}

string Card::getName(){
    vector<string> names({"Ace", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"});
    return names[value] + " of " + suit;
}
int Card::getNumber(){
    if(suit == "Clubs"){
        return 100 + value;
    }else if(suit == "Diamonds"){
        return 200 + value;
    }else if(suit == "Hearts"){
        return 300 + value;
    }else{
        return 400 + value;
    }
}

Card::Card(string s, int v){
    suit = s;
    value = v;
    qDebug() << "Creating card:" << QString::fromStdString(suit) << v;
    QString path = QString::fromStdString(getFilePath());
    image = ImageRepository::getImage(path);
};

string Card::getFilePath(){
    vector<string> names({"ace","2","3","4","5","6","7","8","9","10","jack","queen","king","ace"});
    string finalSuit = "";
    for(char& c : suit){
        finalSuit += tolower(c);
    }
    QString qFinalSuit = QString::fromStdString(finalSuit);
    QString qFileName = QString::fromStdString(names[value]) + "_of_" + qFinalSuit + ".png";

    // Use QDir::separator() for a platform-independent directory separator
    return (QCoreApplication::applicationDirPath() + QDir::separator() + "playing_cards" + QDir::separator() + qFileName).toStdString();
}
