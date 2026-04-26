#ifndef WIDGET_H
#define WIDGET_H

#include <QtWidgets/QWidget>

namespace Ui {
class Widget;
}

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = 0);
    ~Widget();

private:
    Ui::Widget *ui;

private slots:
    void numPressed();
    void mathButtonPressed();
    void equalButton();
    void changeNumberSign();
    void acClearing();
    void memoryPlus();
    void memoryMinus();
    void showMemory();
};

#endif // WIDGET_H
