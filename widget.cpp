#include "widget.h"
#include "ui_widget.h"

double calculatorValue = 0;
double memory = 0;
bool divi = false;
bool plus = false;
bool minus = false;
bool times = false;


Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);

    ui->Display->setText(QString::number(calculatorValue));
    QPushButton * numButtons[10];
    for(int i=0; i<10; i++)
    {
        QString buttonName = "b" + QString::number(i);
        numButtons[i] = Widget::findChild<QPushButton*>(buttonName);
        connect(numButtons[i],SIGNAL(released()),this,SLOT(numPressed()));
    }
    connect(ui->bPlus,SIGNAL(released()),this,SLOT(mathButtonPressed()));
    connect(ui->bMinus,SIGNAL(released()),this,SLOT(mathButtonPressed()));
    connect(ui->bTimes,SIGNAL(released()),this,SLOT(mathButtonPressed()));
    connect(ui->bDivide,SIGNAL(released()),this,SLOT(mathButtonPressed()));
    connect(ui->bEqual,SIGNAL(released()),this,SLOT(equalButton()));
    connect(ui->bPlus_Minus,SIGNAL(released()),this,SLOT(changeNumberSign()));
    connect(ui->bAC, SIGNAL(released()),this,SLOT(acClearing()));
    connect(ui->bM_Plus,SIGNAL(released()),this,SLOT(memoryPlus()));
    connect(ui->bM_minus,SIGNAL(released()),this,SLOT(memoryMinus()));
    connect(ui->bM,SIGNAL(released()),this,SLOT(showMemory()));
}

Widget::~Widget()
{
    delete ui;
}

void Widget::numPressed()
{
    QPushButton * button = (QPushButton *)sender();
    QString buttonValue = button->text();
    QString displayValue = ui->Display->text();
    if((displayValue.toDouble() == 0)  || (displayValue.toDouble() == 0.0))
    {
        ui->Display->setText(buttonValue);
    }
    else
    {
        QString newValue = displayValue + button->text();
        double dbNewValue = newValue.toDouble();
        ui->Display->setText(QString::number(dbNewValue,'g',11));
    }
}

void Widget::mathButtonPressed()
{
    divi = false; plus = false; minus = false; times = false;
    QString displayValue = ui->Display->text();
    calculatorValue = displayValue.toDouble();
    QPushButton *button = (QPushButton*)sender();
    QString buttonValue = button->text();
    if(QString::compare(buttonValue,"/",Qt::CaseInsensitive) == 0)
    {
        divi = true;
    }
    else if(QString::compare(buttonValue,"*",Qt::CaseInsensitive) == 0)
    {
        times = true;
    }
    else if(QString::compare(buttonValue,"+",Qt::CaseInsensitive) == 0)
    {
        plus = true;
    }
    else if(QString::compare(buttonValue,"-",Qt::CaseInsensitive) == 0)
    {
        minus = true;
    }
    ui->Display->setText("");
}

void Widget::equalButton()
{
    double solution = 0.0;
    QString displayValue = ui->Display->text();
    double dbDisplayValue = displayValue.toDouble();
    if(plus || minus || times || divi)
    {
        if(plus)
            solution = calculatorValue + dbDisplayValue;
        else if(minus)
            solution = calculatorValue - dbDisplayValue;
        else if(divi)
            solution = calculatorValue / dbDisplayValue;
        else if(times)
            solution = calculatorValue * dbDisplayValue;
    }
    ui->Display->setText(QString::number(solution));
}

void Widget::changeNumberSign()
{
    QString displayValue = ui->Display->text();
    QRegExp reg("[-]?[0-9.]*");
    if(reg.exactMatch(displayValue))
    {
        double dbDisplayValue = displayValue.toDouble();
        double dbDisplayValueSign = -1 * dbDisplayValue;
        ui->Display->setText(QString::number(dbDisplayValueSign));
    }
}

void Widget::acClearing()
{
    calculatorValue = 0;
    ui->Display->setText(QString::number(0));
}

void Widget::memoryPlus()
{
    memory = memory + ui->Display->text().toDouble();
}

void Widget::memoryMinus()
{
    memory = memory - ui->Display->text().toDouble();
}

void Widget::showMemory()
{
    ui->Display->setText(QString::number(memory));
    memory = 0;
}
