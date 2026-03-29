#ifndef NARUTO_KING_H
#define NARUTO_KING_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class naruto_king;
}
QT_END_NAMESPACE

class naruto_king : public QMainWindow
{
    Q_OBJECT

public:
    explicit naruto_king(QWidget *parent = nullptr);
    ~naruto_king() override;

private:
    Ui::naruto_king *ui;
};
#endif // NARUTO_KING_H
