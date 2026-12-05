#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <iostream>
#include <math.h>
using namespace std;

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

long long int fact(long long int n)
{
    if (n <= 1)
        return 1;
    return n*fact(n-1);
}

void MainWindow::on_pushButton_clicked() // кнопка действия
{
    QString ss = ui->lineEdit->text();
    bool flag = true;
    long long int input = ss.toInt(&flag);

    if (flag)
    {
        if (input > 0 && input <= 20)
        {
            long long int output = fact(input);
            ui->label->setText(QString::number(output));
        }
        else
        {
            ui->label->setText("число должно быть от 1 до 20");
        }
    }
    else
    {
        ui->label->setText("число не целое");
    }
}
