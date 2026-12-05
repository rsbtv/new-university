#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <iostream>
#include <cmath>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->label->hide();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    int result;
    bool flag;
    QString num=ui->lineEdit->text();
    result=num.toInt(&flag,16);// <--  сс из которой надо перевести
    if (flag)
    {
        if (result>0)
        {
            num.setNum(result,8);// <-- сс в которую надо перевести
            ui->label->setText(num);
            ui->label->show();
        }
        else
        {
            ui->label->setText("Ошибка");
            ui->label->show();
        }


    }
    else
    {
        ui->label->setText("Хуйню поришь");
        ui->label->show();
    }
}

void MainWindow::on_pushButton_fak_clicked()
{
    int result=1;
    int n =ui->lineEdit->text().toInt();
    for (int i =1;i<(n+1);i++)
    {
        result*=i;
    }
    ui->label->setNum(result);
    ui->label->show();
}

int MainWindow::fak(int fak1)
{
    if (fak1<0)
    {
        return 0;
    }
    else if (fak1==0)
    {
        return 1;
    }
    else
    {
        return fak1*fak(fak1-1);
    }
}

void MainWindow::on_pushButton_fak_rek_clicked()
{
    int result;
    int n=ui->lineEdit->text().toInt();
    result=fak(n);

    ui->label->setNum(result);
    ui->label->show();
}
