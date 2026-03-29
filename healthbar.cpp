#include "healthbar.h"
#include <QGraphicsScene>
#include <QPixmap>
#include <QFont>
#include <QDebug>

HealthBar::HealthBar(bool isAngelaBar)
{
    this->isAngelaBar = isAngelaBar;
    currentHealth = 100;

    // 修正图片路径，使用Anqila文件夹，和你的资源文件完全一致
    QPixmap pix = QPixmap(":/Anqila/healthbar.png");
    if (pix.isNull()) {
        qDebug() << "血条图片未找到！请检查Anqila/healthbar.png是否存在";
        setPixmap(QPixmap());
    } else {
        setPixmap(pix.scaled(400, 64));
    }

    // 创建血量文字
    healthText = new QGraphicsTextItem(QString::number(currentHealth) + "%", this);
    healthText->setFont(QFont("Arial", 20));
    healthText->setPos(170, 20);
    if (isAngelaBar) {
        healthText->setDefaultTextColor(Qt::red);
    } else {
        healthText->setDefaultTextColor(Qt::red);
    }
}

void HealthBar::setHealth(int health)
{
    currentHealth = health;
    if (currentHealth < 0) {
        currentHealth = 0;
    }
    healthText->setPlainText(QString::number(currentHealth) + "%");

    // 调整血条的显示（这里简化，实际可以根据血量调整血条的宽度，这里用文字显示）
    // 实际可以用QGraphicsRectItem来绘制血条，这里用图片的话可以调整图片的显示区域
    // 这里简化处理，只更新文字
}