#ifndef SKILL_H
#define SKILL_H

#include <QGraphicsPixmapItem>
#include <QTimer>

class Character;

class Skill : public QGraphicsPixmapItem
{
public:
    Skill(bool isAngelaSkill, bool isUlt, Character *owner);
    int xVelocity;
    int yVelocity;
    bool m_isExpired;
    bool isAngelaSkill;
    bool isUlt;
    Character *owner;
    int damage;
    bool hasHit; // 新增：标记是否已经命中敌人，避免重复造成伤害

    void setVelocity(int x, int y);
    void updatePosition();
    bool isExpired();
    void checkCollision();
};

#endif // SKILL_H