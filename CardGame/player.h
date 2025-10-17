#ifndef PLAYER_H
#define PLAYER_H
#include "hand.h"
#include <string>
using namespace std;


class Player{    
public:
    string name;
    int score = 0;
    Hand hand;
    Player(string n);

};


#endif // PLAYER_H
