#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "game.h"
#include "deck.h"
#include <QPixmap>
#include <QLabel>
#include <QDir>
#include <QStringList>
#include <QRandomGenerator>
#include <QGridLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::PonkCasino)
    , game(new Game())
{
    ui->setupUi(this);
    qDebug() << "Current working directory:" << QDir::currentPath();

    ui->botHand->setAttribute(Qt::WA_TranslucentBackground);
    ui->playerHand->setAttribute(Qt::WA_TranslucentBackground);
    ui->alert->setAttribute(Qt::WA_TranslucentBackground);
    ui->noMoreCards->setAttribute(Qt::WA_TranslucentBackground);
    ui->winner->setAttribute(Qt::WA_TranslucentBackground);
    ui->scoreP->setAttribute(Qt::WA_TranslucentBackground);
    ui->scoreC->setAttribute(Qt::WA_TranslucentBackground);

    ui->newGame->hide();
    ui->confirmSwaps->hide();

    ui->scoreP->setText(QString::fromStdString(to_string(game->pScore)));
    ui->scoreC->setText(QString::fromStdString(to_string(game->cScore)));

    game->deck->createDeck();
    game->deck->shuffle();

    connect(ui->dealButton, &QPushButton::clicked, this, &MainWindow::dealCards);
    connect(ui->newGame, &QPushButton::clicked, this, &MainWindow::newGame);

    cardLabels = {
        ui->testCard,
        ui->testCard_2,
        ui->testCard_3,
        ui->testCard_4,
        ui->testCard_5
    };

    botCardLabels = {
        ui->testCard_6,
        ui->testCard_7,
        ui->testCard_8,
        ui->testCard_9,
        ui->testCard_10
    };

    swapButtons = {
        ui->swap,
        ui->swap2,
        ui->swap3,
        ui->swap4,
        ui->swap5
    };
    connect(ui->confirmSwaps, &QPushButton::clicked, this, &MainWindow::confirmSwaps);
    connect(ui->swap, &QPushButton::clicked, this, &MainWindow::selectSwap);
    connect(ui->swap2, &QPushButton::clicked, this, &MainWindow::selectSwap);
    connect(ui->swap3, &QPushButton::clicked, this, &MainWindow::selectSwap);
    connect(ui->swap4, &QPushButton::clicked, this, &MainWindow::selectSwap);
    connect(ui->swap5, &QPushButton::clicked, this, &MainWindow::selectSwap);

    for(int i = 0; i < 5; i++){
        cardLabels[i]->setPixmap(emptyCard->scaled(153, 229));
        botCardLabels[i]->setPixmap(emptyCard->scaled(95, 139));
        swapButtons[i]->hide();
    }
}

//Deals all cards and starts round
void MainWindow::dealCards() {
    game->player->hand.dealHand(*game->deck);
    game->player->hand.sortGroup();
    game->computer->hand.dealHand(*game->deck);
    game->computer->hand.sortGroup();

    game->player->hand.swaps.clear();

    ui->confirmSwaps->setText("Confirm Hand");
    ui->alert->setText("");
    ui->confirmSwaps->show();
    ui->winner->setText("");
    ui->dealButton->hide();
    ui->dealButton->setText("Next Round");

    int i = 0;
    if(game->cScore + game->pScore == 4){
        for (Card& card : game->player->hand.getHand()) {
            if (i < cardLabels.size()) {
                cardLabels[i]->setPixmap(card.image.scaled(153, 229));
                i++;
            }
        }
    }else{
        for (Card& card : game->player->hand.getHand()) {
            if (i < cardLabels.size()) {
                cardLabels[i]->setPixmap(card.image.scaled(153, 229));
                swapButtons[i]->show();
                i++;
            }
        }
    }
    i = 0;
    for (Card& card : game->computer->hand.getHand()) {
        if (i < botCardLabels.size()) {
            botCardLabels[i]->setPixmap(card.image.scaled(95, 139));
            i++;
        }
    }


    ui->playerHand->setText("Your Current Hand: " + game->player->hand.bestName(game->player->hand.getBest()));
    ui->botHand->setText("Computer's Current Hand: " + game->computer->hand.bestName(game->computer->hand.getBest()));

}

//End of the round
void MainWindow::result(){

    ui->playerHand->setText("Your Final Hand: " + game->player->hand.bestName(game->player->hand.getBest()));
    ui->botHand->setText("Computer's Final Hand: " + game->computer->hand.bestName(game->computer->hand.getBest()));
    game->player->hand.sortGroup();
    game->computer->hand.sortGroup();

    if(game->roundWin() == 1){
        game->pScore += 1;
        ui->alert->setText("Player wins this round!");
    }else if(game->roundWin() == -1){
        game->cScore += 1;
        ui->alert->setText("Computer wins this round!");
    }else{
        ui->alert->setText("It's a Draw!");
    }

    ui->scoreP->setText(QString::fromStdString(to_string(game->pScore)));
    ui->scoreC->setText(QString::fromStdString(to_string(game->cScore)));

    if(game->deck->pack.size() < 10){
        if(game->cScore > game->pScore){
            ui->winner->setText("COMPUTER WINS THE GAME!");
        }else if(game->pScore > game->cScore){
            ui->winner->setText("PLAYER WINS THE GAME!");
        }else{
            ui->winner->setText("IT'S A DRAW!");
        }
        ui->newGame->show();
        ui->dealButton->hide();
    }
}

//Starts a new game
void MainWindow::newGame(){
    game->deck->createDeck();
    game->deck->shuffle();
    game->pScore = 0;
    game->cScore = 0;

    ui->newGame->hide();
    ui->confirmSwaps->hide();
    ui->confirmSwaps->setText("Confirm Swaps");
    ui->dealButton->show();
    ui->scoreP->setText(QString::fromStdString(to_string(game->pScore)));
    ui->scoreC->setText(QString::fromStdString(to_string(game->cScore)));

    ui->playerHand->setText("");
    ui->botHand->setText("");
    ui->dealButton->setText("Deal");
    ui->noMoreCards->setText("");
    ui->winner->setText("");
    ui->alert->setText("");

    for(int i = 0; i < 5; i++){
        cardLabels[i]->setPixmap(emptyCard->scaled(153, 229));
        botCardLabels[i]->setPixmap(emptyCard->scaled(95, 139));
        swapButtons[i]->hide();
    }
}

//Selects cards to swap
void MainWindow::selectSwap() {
    QPushButton* swap = qobject_cast<QPushButton*>(sender());
    ui->confirmSwaps->setText("Confirm Swaps");
    int i = 1;
    for (QPushButton* button : swapButtons) {
        if (swap == button) {
            button->hide();
            game->player->hand.swaps.push_back(i);
            qDebug() << "Selected card for swap:" << i;
        }
        i++;
    }
}

//Performs Swaps
void MainWindow::confirmSwaps(){
    game->player->hand.swapCard(game->player->hand.swaps, *game->deck);
    game->player->hand.sortGroup();
    int i = 0;
    for (Card& card : game->player->hand.getHand()) {
        if (i < cardLabels.size()) {
            cardLabels[i]->setPixmap(card.image.scaled(153, 229));
            swapButtons[i]->hide();
            i++;
        }
    }

    //If isn't last round
    if(game->cScore + game->pScore != 4){
        game->computer->hand.findBestSwap(*game->deck);
        game->computer->hand.sortGroup();
        i = 0;
        for (Card& card : game->computer->hand.getHand()) {
            if (i < botCardLabels.size()) {
                botCardLabels[i]->setPixmap(card.image.scaled(95, 139));
                i++;
            }
        }
    }

    game->player->hand.sortGroup();
    game->computer->hand.sortGroup();
    ui->confirmSwaps->hide();
    ui->dealButton->show();
    result();
}

MainWindow::~MainWindow(){
    delete game;
    delete ui;
}
