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
    QString s = ui->lineEdit->text();

    bool flag = true;

    int c = s.toInt(&flag);

    if (flag)
    {
        QString mass = "0123456789ABCDEF";
        QString fin = "";

        bool otric = false;

        if (c < 0)
        {
            otric = true;
            c = abs(c);
        }
        if (c == 0)
        {
            ui->label->setNum(0);
        }
        else
        {
            while (c > 0)
            {
                int buf = c % 16;
                fin = fin + mass[buf];
                c = c / 16;
            }

            QString otv = "";

            if (otric)
            {
                otv = otv + "-";
            }

            for (int i = fin.length(); i >= 0; i--)
            {
                otv = otv + fin[i];
            }


            ui->label->setText(otv);
        }
    }
    else
    {
        ui->label->setText("ошибка, введено не число");
    }


}
