#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : //конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow() //деструктор
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    int starCount1=ui->spinBox->value();
    ui->widget->starsCount=starCount1;
    ui->widget->drawHouse();
    ui->widget->repaint();


}
