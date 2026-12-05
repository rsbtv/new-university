#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <math.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) // Конструктор
{
    ui->setupUi(this);
    ui->label_res->clear();
    setWindowTitle("Перевод десятичного числа в 8-ричную систему счисления");
}

MainWindow::~MainWindow() // Деструктор
{
    delete ui;
}


void MainWindow::on_pushButton_convert_clicked() //перевод числа из 10-ричной СС в 8-ричную СС
{
    long long int result;
    bool flag;
    QString number=ui->lineEdit->text();
    result = number.toLongLong(&flag,10);// запрос числа в 10 СС
    if (flag)
    {
        if (result <= 9223372036854775807 && result >= 0) //если число в границах значения int
        {
            number.setNum(result,8);// <-- сс в которую надо перевести
            ui->label_res->setText(number);
            ui->label_res->show();
        }
        else if (result < 0 && result >= -9223372036854775807)
        {
            result = llabs(result);
            number.setNum(result, 8);
            ui->label_res->setText("-"+number);
            ui->label_res->show();
        }
        else if (result == -9223372036854775808)
        {
            QMessageBox::information(this, "Ошибка", "Введено неверное значение", QMessageBox::Ok);
            ui->label_res->clear();

        }
    }
    else
    {
        QMessageBox::information(this, "Ошибка", "Введено неверное значение", QMessageBox::Ok);
        ui->label_res->clear();
    }
}

