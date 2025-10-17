#ifndef GAME_H
#define GAME_H
#include "player.h"
#include <string>
using namespace std;

class Game{

public:
    Game();
    Player* player = new Player("Player");
    Player* computer = new Player("Bot");
    Deck* deck = new Deck();
    int roundWin(void);
    int pScore = 0;
    int cScore = 0;
    int compareHands(void);

};

#endif // GAME_H
