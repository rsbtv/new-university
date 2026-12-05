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


    if (!s.isEmpty())
    {
        s.toInt(&flag);

        if (flag)
        {
            ui->label->setText("Это целое число");
            this->setStyleSheet("background-color: red;");
        }
        else
        {
            s.toDouble(&flag);

            if (flag)
            {
                ui->label->setText("Это вещественное число");
                this->setStyleSheet("background-color: yellow;");
            }
            else
            {
                ui->label->setText("Это не число");
                this->setStyleSheet("background-color: gray;");
            }
        }
    }
    else
    {
        ui->label->setText("Это пустая строка");
        this->setStyleSheet("background-color: darkgray;");
    }

}
