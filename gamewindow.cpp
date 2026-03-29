#include "gamewindow.h"
#include <QGraphicsPixmapItem>
#include <QBrush>
#include <QImage>
#include <QSoundEffect>
#include <QResizeEvent>

GameWindow::GameWindow(QWidget *parent)
    : QGraphicsView(parent)
{
    // 创建场景（固定800x600，不缩放、不滑动，彻底解决窗口太大问题）
    scene = new QGraphicsScene(this);
    setScene(scene);
    setFixedSize(800, 600); // 固定窗口大小，无需上下滑动，适配所有素材
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scene->setSceneRect(0, 0, 800, 600); // 场景和窗口一样大，无白边

    // 设置背景地图（强制铺满，不缩放变形）
    QPixmap mapPix = QPixmap(":/map.jpg");
    if (mapPix.isNull()) {
        // 图片加载失败提示（方便你排查）
        QGraphicsTextItem *tip = new QGraphicsTextItem("地图图片未找到！请检查map.jpg是否在资源根目录");
        tip->setFont(QFont("Arial", 12));
        tip->setDefaultTextColor(Qt::red);
        tip->setPos(10, 10);
        scene->addItem(tip);
    } else {
        QGraphicsPixmapItem *map = new QGraphicsPixmapItem(mapPix.scaled(800, 600, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        map->setPos(0, 0);
        scene->addItem(map);
    }

    // 创建人物（修正路径，使用Anqila文件夹，和你的资源文件完全一致）
    angela = new Character(true); // true表示安琪拉（左侧人物）
    angela->setPos(100, 600 - 128 - 50); // 固定位置，底部居中偏左，不被遮挡
    scene->addItem(angela);

    itachi = new Character(false); // false表示宇智波鼬（右侧人物）
    itachi->setPos(800 - 128 - 100, 600 - 128 - 50); // 固定位置，底部居中偏右
    scene->addItem(itachi);

    // 创建血条（固定位置，不随窗口变动）
    angelaHealth = new HealthBar(true);
    angelaHealth->setPos(50, 20);
    scene->addItem(angelaHealth);
    angelaHealth->setHealth(100);

    itachiHealth = new HealthBar(false);
    itachiHealth->setPos(800 - 450, 20);
    scene->addItem(itachiHealth);
    itachiHealth->setHealth(100);

    // 加载音效（使用你资源里的正确后缀）
    angelaUltSound = new QSoundEffect(this);
    angelaUltSound->setSource(QUrl("qrc:/audio/huoshaopp.wav.wav"));
    itachiUltSound = new QSoundEffect(this);
    itachiUltSound->setSource(QUrl("qrc:/audio/amatearasu.wav.wav"));

    // 游戏定时器（确保按键响应流畅）
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &GameWindow::updateGame);
    gameTimer->start(16); // 60fps，按键无延迟

    // 强制窗口获得焦点，解决按键无响应
    setFocusPolicy(Qt::StrongFocus);
}

void GameWindow::keyPressEvent(QKeyEvent *event)
{
    // 安琪拉的控制（简化逻辑，确保按键100%响应）
    if (event->key() == Qt::Key_A) {
        angela->setLeftPressed(true);
    }
    if (event->key() == Qt::Key_D) {
        angela->setRightPressed(true);
    }
    if (event->key() == Qt::Key_K) {
        angela->jump();
    }
    if (event->key() == Qt::Key_U) {
        angela->attack(false); // false是远攻
    }
    if (event->key() == Qt::Key_I) {
        if (angela->canUseUlt()) {
            angela->attack(true); // true是大招
            angelaUltSound->play();
        }
    }
    // 宇智波鼬的控制
    if (event->key() == Qt::Key_Left) {
        itachi->setLeftPressed(true);
    }
    if (event->key() == Qt::Key_Right) {
        itachi->setRightPressed(true);
    }
    if (event->key() == Qt::Key_2) {
        itachi->jump();
    }
    if (event->key() == Qt::Key_4) {
        itachi->attack(false);
    }
    if (event->key() == Qt::Key_5) {
        if (itachi->canUseUlt()) {
            itachi->attack(true);
            itachiUltSound->play();
        }
    }
}

void GameWindow::keyReleaseEvent(QKeyEvent *event)
{
    // 按键松开时停止移动，避免人物一直移动
    if (event->key() == Qt::Key_A) {
        angela->setLeftPressed(false);
    }
    if (event->key() == Qt::Key_D) {
        angela->setRightPressed(false);
    }
    if (event->key() == Qt::Key_Left) {
        itachi->setLeftPressed(false);
    }
    if (event->key() == Qt::Key_Right) {
        itachi->setRightPressed(false);
    }
}

// 取消窗口缩放，固定大小，无需调整位置
void GameWindow::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
}

void GameWindow::updateGame()
{
    angela->updatePosition();
    itachi->updatePosition();
    angela->updateSkills();
    itachi->updateSkills();
    angelaHealth->setHealth(angela->getHealth());
    itachiHealth->setHealth(itachi->getHealth());
    checkGameOver();
}

void GameWindow::checkGameOver()
{
    if (angela->getHealth()<= 0) {
        gameTimer->stop();
        QGraphicsTextItem *winText = new QGraphicsTextItem("宇智波鼬 获胜！");
        winText->setFont(QFont("Arial", 40));
        winText->setPos(800/2 - 150, 600/2 - 20);
        winText->setDefaultTextColor(Qt::red);
        scene->addItem(winText);
    }
    if (itachi->getHealth() <= 0) {
        gameTimer->stop();
        QGraphicsTextItem *winText = new QGraphicsTextItem("安琪拉 获胜！");
        winText->setFont(QFont("Arial", 40));
        winText->setPos(800/2 - 150, 600/2 - 20);
        winText->setDefaultTextColor(Qt::red);
        scene->addItem(winText);
    }
}