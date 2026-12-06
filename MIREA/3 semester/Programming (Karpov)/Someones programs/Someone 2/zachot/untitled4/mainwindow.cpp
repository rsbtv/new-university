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
        a=str.toInt(&flag,16);
        if (flag)
        {
            str1.setNum(a,2);
            int s=str1.size();
            int b=s%4;
            int k=4-b;
            if (k<4)
            for(int i=0;i<k;i++)
                str1="0"+str1;
        }
        else
        {
            ui->label->setText("Ошибка!");
        }
        ui->lineEdit_2->setText(str1);

}
