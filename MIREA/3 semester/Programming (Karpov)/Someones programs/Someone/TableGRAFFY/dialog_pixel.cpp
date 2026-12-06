#include "dialog_pixel.h"
#include "ui_dialog_pixel.h"

Dialog_pixel::Dialog_pixel(QWidget *parent) ://конструктор
    QDialog(parent),
    ui(new Ui::Dialog_pixel)
{
    ui->setupUi(this);
    this->setWindowTitle("Цвет точки");

    ui->spinBox_red->setValue(0);//устанавливаем начальные значения
    ui->spinBox_green->setValue(0);//устанавливаем начальные значения
    ui->spinBox_blue->setValue(0);//устанавливаем начальные значения
    ui->spinBox_alpha->setValue(255);//устанавливаем начальные значения

    ui->spinBox_red->setMaximum(255);//устанавливаем максимальные значения
    ui->spinBox_green->setMaximum(255);//устанавливаем максимальные значения
    ui->spinBox_blue->setMaximum(255);//устанавливаем максимальные значения
    ui->spinBox_red->setMinimum(0);//устанавливаем минимальные значения
    ui->spinBox_green->setMinimum(0);//устанавливаем минимальные значения
    ui->spinBox_blue->setMinimum(0);//устанавливаем минимальные значения
    ui->spinBox_alpha->setMaximum(255);//устанавливаем максимальные значения
    ui->spinBox_alpha->setMinimum(0);//устанавливаем минимальные значения
    ui->spinBox_width->setMaximum(20);//устанавливаем максимальыне значения
    ui->spinBox_width->setMinimum(0);//устанавливаем минимальные значения

    flag_close=false;
}

Dialog_pixel::~Dialog_pixel()//деструктор
{
    delete ui;
}

void Dialog_pixel::setValue(my_pen n_pen)//устанавливаем значения
{
    n_pen.GetColor(alpha,red,green,blue);

    ui->spinBox_red->setValue(red);
    ui->spinBox_green->setValue(green);
    ui->spinBox_blue->setValue(blue);
    ui->spinBox_alpha->setValue(alpha);
    ui->spinBox_width->setValue(n_pen.GetWidth());

}

void Dialog_pixel::on_pushButton_ok_clicked() //вводим заданные параметры
{
    red=ui->spinBox_red->value();
    green=ui->spinBox_green->value();
    blue=ui->spinBox_blue->value();
    alpha=ui->spinBox_alpha->value();
    m_pen.SetWidth(ui->spinBox_width->value());
    flag_close=true;
    close();
}





