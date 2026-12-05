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
    QString str,str1;
    int a;
    bool flag;



        str=ui->lineEdit->text();
        a=str.toInt(&flag,10);
        if (a<0)
        {
            str1.setNum(abs(a),16);
            ui->lineEdit_2->setText("-" + str1);

        }
        else
        {
            if (flag)
            {
                str1.setNum(a,16);
                ui->lineEdit_2->setText(str1);
            }
            else
            {
                ui->label->setText("Ошибка!");
            }
        }
}
