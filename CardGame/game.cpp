#include "game.h"
#include "hand.h"
#include "player.h"
#include "deck.h"
#include <vector>
#include <QString>
#include <QDebug>
using namespace std;

Game::Game() {

    deck = new Deck();
    deck->createDeck();
    deck->shuffle();

    player->hand.dealHand(*deck);
    computer->hand.dealHand(*deck);
}

//Calculates who wins round
int Game::roundWin(){
    vector<QString> hands = {"stfl","four","full","flsh","strt","trio","twop","pair","high"};
    int pHand = -1;
    int cHand = -1;
    int i = 0;
    for(const QString& hand : hands){
        if(player->hand.getBest() == hand){
            pHand = i;
            qDebug() << "Player hand: " << hand << ", " << QString::fromStdString(to_string(i));
        }
        if(computer->hand.getBest() == hand){
            cHand = i;
            qDebug() << "Computer hand: " << hand << ", " << QString::fromStdString(to_string(i));
        }
        i++;
    }

    int result = compareHands();
    if(pHand == cHand){
        if(result == 1){
            qDebug() << "Player wins (hands equal)";
            return 1;
        }else if(result == -1){
            qDebug() << "Computer wins (hands equal)";
            return -1;
        }else{
            qDebug() << "Draw!";
            return 0;
        }
    }else if(pHand < cHand){
        qDebug() << "Player wins";
        return 1;
    }else{
        qDebug() << "Computer wins";
        return -1;
    }
}

//If hand types are equal, compares rest of hand
int Game::compareHands() {
    QVector<Card> playerCards = player->hand.getHand();
    QVector<Card> computerCards = computer->hand.getHand();

    for(int i = 0; i < 5; i++){
        if (playerCards[i].getValue() > computerCards[i].getValue()) {
            return 1;
        } else if (playerCards[i].getValue() < computerCards[i].getValue()) {
            return -1;
        }
    }

    return 0;
}
