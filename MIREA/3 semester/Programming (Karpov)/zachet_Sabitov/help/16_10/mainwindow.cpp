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

void MainWindow::on_pushButton_clicked()
{
    QString ss = ui->lineEdit->text();
    string s = ss.toStdString();
    string mass = "0123456789ABCDEF";

    unsigned long long int d = s.length() - 1; // степень 16и
    double res = 0;
    bool flag_err = false;
    for (unsigned long long int i = 0; i < s.length(); i++)
    {
        bool flag = false;
        unsigned long long int ch = 0;
        for (unsigned long long j = 0; j < mass.length(); j++)
        {
            if (s[i] == mass[j])
            {
                ch = j;
                flag = true;
                break;
            }
        }

        if (flag)
        {
            res = res + (ch * pow(16,d));
            d--;
        }
        else
        {
            flag_err = true;
            break;
        }
    }

    if (!flag_err)
        ui->label->setNum(res);
    else
        ui->label->setText("Ошибка. Введен символ, не входящий в 16иричную СС, или символ введен не с большой буквы");


}
