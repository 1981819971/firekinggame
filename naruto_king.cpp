#include "naruto_king.h"
#include "./ui_naruto_king.h"

naruto_king::naruto_king(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::naruto_king)
{
    ui->setupUi(this);
}

naruto_king::~naruto_king()
{
    delete ui;
}
