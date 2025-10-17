#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "game.h"
#include <QMainWindow>
#include <QVector>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QCoreApplication>

QT_BEGIN_NAMESPACE
namespace Ui {
class PonkCasino;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void dealCards();
    void newGame();
    void confirmSwaps();
    void selectSwap();
    void result();
    QPixmap* emptyCard = new QPixmap(QCoreApplication::applicationDirPath() + "/playing_cards/back.png");

private:
    Ui::PonkCasino *ui;
    Game* game;
    QVector<QLabel*> cardLabels;
    QVector<QLabel*> botCardLabels;
    QVector<QPushButton*> swapButtons;
};
#endif // MAINWINDOW_H
