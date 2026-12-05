#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) //конструктор
{
    ui->setupUi(this);
}

MainWindow::~MainWindow() // деструктор
{
    delete ui;
}


void MainWindow::on_pushButton_recursion_clicked() //нажата кнопка рекурсии
{
    QString stroka = ui->lineEdit_number->text();
    bool flag;
    long long int input = stroka.toInt(&flag);

    if (flag)
    {
        if (input >= 0 && input <= 20)
        {
            long long int output = factorial(input);
            ui->label_res->setText(QString::number(output));
        }
        else
        {
            QMessageBox::information(this, "Ошибка", "Число должно быть от 1 до 20", QMessageBox::Ok);
            ui->label_res->clear();
        }
    }
    else
    {
        QMessageBox::information(this, "Ошибка", "Введено неверное значение", QMessageBox::Ok);
        ui->label_res->clear();
    }
}


long long int MainWindow::factorial( long long int number) //собственно рекурсия
{
    if (number<0)
    {
        return 0;
    }
    else if (number <= 1)
    {
        return 1;
    }
    else
    {
        return number*factorial(number-1);
    }
}

