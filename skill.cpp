#include "skill.h"
#include "character.h"
#include <QGraphicsScene>
#include <QPixmap>
#include <QDebug>

Skill::Skill(bool isAngelaSkill, bool isUlt, Character *owner)
{
    this->isAngelaSkill = isAngelaSkill;
    this->isUlt = isUlt;
    this->owner = owner;
    m_isExpired = false;
    xVelocity = 0;
    yVelocity = 0;
    setZValue(10); // 默认放在人物上面
    hasHit = false; // 初始化：还没命中敌人

    // 修正图片路径，使用Anqila文件夹，和你的资源文件完全一致
    if (isAngelaSkill) {
        if (isUlt) {
            QPixmap pix = QPixmap(":/Anqila/laser.png");
            if (pix.isNull()) {
                qDebug() << "激光图片未找到！请检查Anqila/laser.png是否存在";
                setPixmap(QPixmap());
                damage = 10; // 降低安琪拉大招伤害
            } else {
                // 强制覆盖整个场景
                setPixmap(pix.scaled(800, 600));
                damage = 10; // 降低安琪拉大招伤害
            }
        } else {
            QPixmap pix = QPixmap(":/Anqila/fireball.png");
            if (pix.isNull()) {
                qDebug() << "火球图片未找到！请检查Anqila/fireball.png是否存在";
                setPixmap(QPixmap());
                damage = 5;
            } else {
                setPixmap(pix.scaled(64, 64));
                damage = 5;
            }
        }
    } else {
        if (isUlt) {
            QPixmap pix = QPixmap(":/Anqila/amatearasu.png");
            if (pix.isNull()) {
                qDebug() << "阿玛特拉斯特效未找到！请检查Anqila/amatearasu.png是否存在";
                setPixmap(QPixmap());
                damage = 25; // 降低宇智波鼬大招伤害
            } else {
                // 强制覆盖整个场景
                setPixmap(pix.scaled(800, 600));
                damage = 25; // 降低宇智波鼬大招伤害
            }
        } else {
            QPixmap pix = QPixmap(":/Anqila/crow.png");
            if (pix.isNull()) {
                qDebug() << "乌鸦图片未找到！请检查Anqila/crow.png是否存在";
                setPixmap(QPixmap());
                damage = 5;
            } else {
                setPixmap(pix.scaled(64, 64));
                damage = 5;
            }
        }
    }
}

void Skill::setVelocity(int x, int y)
{
    xVelocity = x;
    yVelocity = y;
}

void Skill::updatePosition()
{
    setPos(x() + xVelocity, y() + yVelocity);

    // 取消超出场景的判断，让特效一直显示直到大招结束
    // if (x() < 0 || x() > scene()->sceneRect().width() || y() < 0 || y() > scene()->sceneRect().height()) {
    //     m_isExpired = true;
    //     qDebug() << "技能超出场景，被移除！";
    // }

    checkCollision();
}

bool Skill::isExpired()
{
    return m_isExpired;
}

void Skill::checkCollision()
{
    QList<QGraphicsItem*> collidingItems = this->collidingItems();
    for (QGraphicsItem *item : collidingItems) {
        Character *enemy = dynamic_cast<Character*>(item);
        if (enemy && enemy != owner && !hasHit) {
            enemy->takeDamage(damage);
            if (isAngelaSkill && !isUlt) {
                // 火球的灼伤效果
                enemy->applyBurn();
            }
            // 大招特效不因为命中而消失，但是只造成一次伤害
            if (!isUlt) {
                m_isExpired = true;
            } else {
                hasHit = true; // 标记已经命中敌人，不会再造成伤害
            }
            qDebug() << "技能命中敌人，造成伤害：" << damage;
            break;
        }
    }
}