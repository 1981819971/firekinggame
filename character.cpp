#include "character.h"
#include <QGraphicsScene>
#include <QPixmap>
#include <QRandomGenerator>
#include <QDebug>

Character::Character(bool isAngela)
{
    this->isAngela = isAngela;
    leftPressed = false;
    rightPressed = false;
    isJumping = false;
    yVelocity = 0;
    health = 100;
    ultCD = 0;
    ultCDTimer = 0;
    isUsingUlt = false;
    ultDuration = 0;
    ultDurationTimer = 0;
    burnTimer = 0;
    isBurning = false;

    loadSprite();
}

void Character::loadSprite()
{
    // 修正图片路径，使用Anqila文件夹，和你的资源文件完全一致
    if (isAngela) {
        QPixmap pix = QPixmap(":/Anqila/angela.png");
        if (pix.isNull()) {
            // 图片加载失败提示
            setPixmap(QPixmap());
            qDebug() << "安琪拉图片未找到！请检查Anqila/angela.png是否存在";
        } else {
            setPixmap(pix.scaled(128, 128));
        }
    } else {
        QPixmap pix = QPixmap(":/Anqila/itachi.png");
        if (pix.isNull()) {
            // 图片加载失败提示
            setPixmap(QPixmap());
            qDebug() << "宇智波鼬图片未找到！请检查Anqila/itachi.png是否存在";
        } else {
            setPixmap(pix.scaled(128, 128));
        }
    }
}

void Character::setLeftPressed(bool pressed)
{
    leftPressed = pressed;
}

void Character::setRightPressed(bool pressed)
{
    rightPressed = pressed;
}

void Character::jump()
{
    if (!isJumping) {
        yVelocity = -20;
        isJumping = true;
    }
}

void Character::attack(bool isUlt)
{
    if (isUlt) {
        if (canUseUlt()) {
            if (isAngela) {
                createLaser();
                isUsingUlt = true;
                ultDuration = 3 * 60; // 3秒持续时间
                ultDurationTimer = 0;
                ultCD = 30 * 60; // 30秒CD
                ultCDTimer = 0;
                qDebug() << "安琪拉大招触发！";
            } else {
                createAmatearasu();
                isUsingUlt = true; // 宇智波鼬也设置大招状态
                ultDuration = 3 * 60; // 3秒持续时间
                ultDurationTimer = 0;
                ultCD = 30 * 60;
                ultCDTimer = 0;
                qDebug() << "宇智波鼬大招触发！";
            }
        } else {
            qDebug() << "大招CD还没好！剩余CD：" << (ultCD - ultCDTimer)/60 << "秒";
        }
    } else {
        if (isAngela) {
            createFireball();
        } else {
            createCrow();
        }
    }
}

void Character::createFireball()
{
    for (int i = 0; i < 3; i++) {
        Skill *fireball = new Skill(true, false, this);
        fireball->setPos(x() + 128, y() + 64 + i*10);
        fireball->setVelocity(8, 0);
        fireball->setZValue(10); // 放在人物上面
        scene()->addItem(fireball);
        skills.append(fireball);
    }
}

void Character::createLaser()
{
    // 强制显示特效，覆盖整个场景
    Skill *laser = new Skill(true, true, this);
    laser->setPos(0, 0); // 从场景左上角开始，覆盖整个场景
    laser->setVelocity(0, 0); // 静止不动
    laser->setZValue(100); // 放在人物最上面
    scene()->addItem(laser);
    skills.append(laser);
}

void Character::createCrow()
{
    for (int i = 0; i < 3; i++) {
        Skill *crow = new Skill(false, false, this);
        crow->setPos(x() - 64, y() + 64 + i*10);
        crow->setVelocity(-8, 0);
        crow->setZValue(10); // 放在人物上面
        scene()->addItem(crow);
        skills.append(crow);
    }
}

void Character::createAmatearasu()
{
    // 找到敌人的位置
    QList<QGraphicsItem*> items = scene()->items();
    Character *enemy = nullptr;
    for (QGraphicsItem *item : items) {
        Character *c = dynamic_cast<Character*>(item);
        if (c && c != this) {
            enemy = c;
            break;
        }
    }
    if (enemy) {
        // 强制显示特效，覆盖敌人位置
        Skill *amatearasu = new Skill(false, true, this);
        amatearasu->setPos(0, 0); // 从场景左上角开始，覆盖整个场景
        amatearasu->setVelocity(0, 0); // 静止不动
        amatearasu->setZValue(100); // 放在人物最上面
        scene()->addItem(amatearasu);
        skills.append(amatearasu);
        qDebug() << "阿玛特拉斯特效创建在敌人位置：" << enemy->x() << enemy->y();
    } else {
        qDebug() << "未找到敌人，无法创建阿玛特拉斯特效！";
    }
}

void Character::updatePosition()
{
    // 左右移动
    if (leftPressed) {
        setPos(x() - 5, y());
        if (x() < 0) {
            setPos(0, y());
        }
    }
    if (rightPressed) {
        setPos(x() + 5, y());
        if (x() + boundingRect().width() > scene()->sceneRect().width()) {
            setPos(scene()->sceneRect().width() - boundingRect().width(), y());
        }
    }

    // 跳跃和重力
    if (isJumping) {
        yVelocity += 1; // 重力
        setPos(x(), y() + yVelocity);
        if (y() + boundingRect().height() >= scene()->sceneRect().height() - 50) { // 调整跳跃的落地位置，留出50像素间距
            setPos(x(), scene()->sceneRect().height() - 50 - boundingRect().height());
            isJumping = false;
            yVelocity = 0;
        }
    }

    // 大招持续时间
    if (isUsingUlt) {
        ultDurationTimer++;
        if (ultDurationTimer >= ultDuration) {
            isUsingUlt = false;
            if (isAngela) {
                qDebug() << "安琪拉大招结束！";
            } else {
                qDebug() << "宇智波鼬大招结束！";
            }
            // 移除所有大招特效
            QList<Skill*> toRemove;
            for (Skill *skill : skills) {
                if (skill->isUlt) {
                    toRemove.append(skill);
                }
            }
            for (Skill *skill : toRemove) {
                scene()->removeItem(skill);
                skills.removeOne(skill);
                delete skill;
            }
        }
    }

    // CD计时
    if (ultCD > 0) {
        ultCDTimer++;
        if (ultCDTimer >= ultCD) {
            ultCD = 0;
            ultCDTimer = 0;
            qDebug() << "大招CD好了！可以再次使用大招了！";
        }
    }

    // 灼伤效果
    if (isBurning) {
        burnTimer++;
        if (burnTimer % 60 == 0) { // 每秒掉1血
            takeDamage(1);
            qDebug() << "敌人受到灼伤伤害，剩余血量：" << getHealth();
        }
        if (burnTimer >= 3 * 60) { // 持续3秒
            isBurning = false;
            burnTimer = 0;
            qDebug() << "灼伤效果结束！";
        }
    }
}

void Character::updateSkills()
{
    // 更新技能位置，移除过期技能
    QList<Skill*> toRemove;
    for (Skill *skill : skills) {
        skill->updatePosition();
        if (skill->isExpired()) {
            toRemove.append(skill);
        }
    }
    for (Skill *skill : toRemove) {
        scene()->removeItem(skill);
        skills.removeOne(skill);
        delete skill;
    }
}

bool Character::canUseUlt()
{
    return ultCD == 0;
}

int Character::getHealth()
{
    return health;
}

void Character::takeDamage(int damage)
{
    health -= damage;
    if (health < 0) {
        health = 0;
    }
    qDebug() << "受到伤害：" << damage << "剩余血量：" << health;
}

void Character::applyBurn()
{
    isBurning = true;
    burnTimer = 0;
    qDebug() << "被灼伤了！";
}