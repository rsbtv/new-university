#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "machine.h"

MainWindow::MainWindow(QWidget *parent) ://конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    fl_draw = false; // проверка изменения числа в Line edit
    this->setFixedSize(this->geometry().width(), this->geometry().height());
    setWindowTitle("Рисование машины");//название диалогового окна
    ui->widget_Paint->create_im(ui->widget_Paint->width(), ui->widget_Paint->height());//создание изображения
}

MainWindow::~MainWindow()//деструктор
{
    delete ui;
}
void MainWindow::on_pushButton_Draw_Im_clicked() // для рисования
{
    machine car, car1, car2;
    car.setXY(500, 100);
    car.drawMachine(ui->widget_Paint->im);

    car1.setXY(500, 200);
    car1.drawMachine(ui->widget_Paint->im);

    car2.setXY(900,900);
    car2.drawMachine(ui->widget_Paint->im);

    repaint(); // рисование
    ui->pushButton_Draw_Im->hide();
}
void MainWindow::on_action_Clear_triggered()// стираем всё
{
    ui->widget_Paint->im.fill(0); // стирание
    repaint(); // рисование
    ui->pushButton_Draw_Im->show();
}




