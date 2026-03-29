#ifndef CHARACTER_H
#define CHARACTER_H

#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QList>
#include "skill.h"

class Character : public QGraphicsPixmapItem
{
public:
    Character(bool isAngela);
    bool leftPressed;
    bool rightPressed;
    bool isJumping;
    int yVelocity;
    int health;
    int ultCD;
    int ultCDTimer;
    bool isUsingUlt;
    int ultDuration;
    int ultDurationTimer;
    bool isAngela;
    QList<Skill*> skills;

    void setLeftPressed(bool pressed);
    void setRightPressed(bool pressed);
    void jump();
    void attack(bool isUlt);
    void updatePosition();
    void updateSkills();
    bool canUseUlt();
    int getHealth();
    void takeDamage(int damage);
    void applyBurn();
    int burnTimer;
    bool isBurning;

private:
    void loadSprite();
    void createFireball();
    void createLaser();
    void createCrow();
    void createAmatearasu();
};

#endif // CHARACTER_H