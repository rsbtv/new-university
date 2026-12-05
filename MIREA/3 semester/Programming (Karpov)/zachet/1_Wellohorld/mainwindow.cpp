#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    ui->label->setText("Hi");
}

void MainWindow::on_pushButton_SetText_clicked()
{
    ui->label->setText(ui->LineEdit->text());
}
void MainWindow::on_pushButton_Writenum_clicked()
{
    int number; //объявили переменную
    number = 715; //присвоили значение
    ui->label->setNum(number+6); // выводим число с увеличением на 6
}

void MainWindow::on_pushButton_SetNum_clicked()
{
    QString stroka; //строка для преобразования
    int number; //число
    bool flag; //признак (флаг) успешности преобразования

    stroka=ui->LineEdit->text(); // считал введенное значение в строку
    number=stroka.toInt(&flag, 10); //преобразуем строку в число с формированием флага и указанием системы счисления

    if (flag) // проверка успешности преобразовнаия
    {//успешно
        stroka.setNum(number,16); // преобразуем число в иную сиситему счисления и сохраняем в той же переменной stroka
                                 // так как её значение больше не нужно
        ui->label->setText(stroka);
    }
    else
    {//не успешно
        ui->label->setText("Число в заданной СС");
    }
}
