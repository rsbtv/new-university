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
    QString str1=ui->lineEdit->text();
    if (str1.isEmpty())
    {
        ui->label->setText("Данные вводимой строки пусты");
        return;
    }
    QString ch=ui->lineEdit_2->text();
    if (ch.length()!=1)
    {
        ui->label->setText("Можно искать только один символ");
        return;
    }
    searcher name;
    name.setStroka(str1);
    int k=name.poisk(ch);
    ui->label->setText("Символ встретился "+QString::number(k)+" раз");
}
