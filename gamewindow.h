#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QTimer>
#include <QKeyEvent>
#include <QSoundEffect>
#include "character.h"
#include "healthbar.h"

class GameWindow : public QGraphicsView
{
    Q_OBJECT
public:
    GameWindow(QWidget *parent = nullptr);
    QGraphicsScene *scene;
    Character *angela;
    Character *itachi;
    HealthBar *angelaHealth;
    HealthBar *itachiHealth;
    QSoundEffect *angelaUltSound;
    QSoundEffect *itachiUltSound;
    QTimer *gameTimer;

    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void checkGameOver();

public slots:
    void updateGame();
};

#endif // GAMEWINDOW_H