#ifndef HEALTHBAR_H
#define HEALTHBAR_H

#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>

class HealthBar : public QGraphicsPixmapItem
{
public:
    HealthBar(bool isAngelaBar);
    int currentHealth;
    QGraphicsTextItem *healthText;
    bool isAngelaBar;

    void setHealth(int health);
};

#endif // HEALTHBAR_H