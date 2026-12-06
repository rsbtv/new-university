#include "dialog_brush.h"
#include "ui_dialog_brush.h"

Dialog_brush::Dialog_brush(QWidget *parent) : //конструктор
    QDialog(parent),
    ui(new Ui::Dialog_brush)
{
    ui->setupUi(this);
    this->setWindowTitle("Параметры заливки");

    //НАСТРОЙКИ on_comboBox_brushStyle_currentIndexChanged

    ui->spinBox_red_2->setValue(0);//устанавливаем начальные значения
    ui->spinBox_green_2->setValue(0);//устанавливаем начальные значения
    ui->spinBox_blue_2->setValue(0);//устанавливаем начальные значения
    ui->spinBox_alpha_2->setValue(255);//устанавливаем начальные значения

    ui->spinBox_red_2->setMaximum(255);//устанавливаем максимальные значения
    ui->spinBox_green_2->setMaximum(255);//устанавливаем максимальные значения
    ui->spinBox_blue_2->setMaximum(255);//устанавливаем максимальные значения
    ui->spinBox_red_2->setMinimum(0);//устанавливаем минимальные значения
    ui->spinBox_green_2->setMinimum(0);//устанавливаем минимальные значения
    ui->spinBox_blue_2->setMinimum(0);//устанавливаем минимальные значения
    ui->spinBox_alpha_2->setMaximum(255);//устанавливаем максимальные значения
    ui->spinBox_alpha_2->setMinimum(0);//устанавливаем минимальные значения

    flag_close=false;
}

Dialog_brush::~Dialog_brush()//деструктор
{
    delete ui;
}

void Dialog_brush::setValue(my_brush br)//устанавливаем значения
{
    br.GetColor(alpha,red,green,blue);

    ui->spinBox_red_2->setValue(red);
    ui->spinBox_green_2->setValue(green);
    ui->spinBox_blue_2->setValue(blue);
    ui->spinBox_alpha_2->setValue(alpha);

    ui->comboBox_brushStyle->setCurrentIndex(br.GetStyle());
//    ui->comboBox_brushStyle->setCurrentIndex(br.GetStyle());
}


void Dialog_brush::on_comboBox_brushStyle_currentIndexChanged(int index)//изменили комбобокс стиля заливки
{
    if (index==0)//если нет заливки
    {

        ui->label_a_2->hide();
        ui->label_b_2->hide();
        ui->label_g_2->hide();
        ui->label_r_2->hide();

        ui->spinBox_alpha_2->hide();
        ui->spinBox_red_2->hide();
        ui->spinBox_green_2->hide();
        ui->spinBox_blue_2->hide();

    }
    else//если выбран стиль (кроме нет заливки)
    {

        ui->label_a_2->show();
        ui->label_b_2->show();
        ui->label_g_2->show();
        ui->label_r_2->show();

        ui->spinBox_alpha_2->show();
        ui->spinBox_red_2->show();
        ui->spinBox_green_2->show();
        ui->spinBox_blue_2->show();

    }
}


void Dialog_brush::on_pushButton_ok_clicked() //вводим заданные параметры
{
    red=ui->spinBox_red_2->value();
    green=ui->spinBox_green_2->value();
    blue=ui->spinBox_blue_2->value();
    alpha=ui->spinBox_alpha_2->value();

    m_brush.SetStyle(ui->comboBox_brushStyle->currentIndex());

    flag_close=true;
    close();
}






