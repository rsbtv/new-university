#include "dialog_pen.h"
#include "ui_dialog_pen.h"

Dialog_pen::Dialog_pen(QWidget *parent) ://конструктор
    QDialog(parent),
    ui(new Ui::Dialog_pen)
{
    ui->setupUi(this);
    this->setWindowTitle("Параметры линии (границы)");//устанавливаем заголовок окна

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

    flag_close=false;

}

Dialog_pen::~Dialog_pen()//деструктор
{
    delete ui;
}

void Dialog_pen::setValue(my_pen n_pen)//устанавливаем значения
{
    n_pen.GetColor(alpha,red,green,blue);

    ui->spinBox_red->setValue(red);
    ui->spinBox_green->setValue(green);
    ui->spinBox_blue->setValue(blue);
    ui->spinBox_alpha->setValue(alpha);

    ui->comboBox_penStyle->setCurrentIndex(n_pen.GetStyle());
    ui->spinBox_width->setValue(n_pen.GetWidth());

}

void Dialog_pen::on_comboBox_penStyle_currentIndexChanged(int index)//изменили комбобокс стиля линии
{
    if (index==0)//если нет линии
    {
        ui->label->hide();
        ui->spinBox_width->hide();
        ui->label_a->hide();
        ui->label_b->hide();
        ui->label_r->hide();
        ui->label_g->hide();
        ui->spinBox_alpha->hide();
        ui->spinBox_red->hide();
        ui->spinBox_green->hide();
        ui->spinBox_blue->hide();

    }
    else//если выбран стиль (кроме нет линии)
    {
        ui->label->show();
        ui->spinBox_width->show();
        ui->label_a->show();
        ui->label_b->show();
        ui->label_r->show();
        ui->label_g->show();
        ui->spinBox_alpha->show();
        ui->spinBox_red->show();
        ui->spinBox_green->show();
        ui->spinBox_blue->show();

    }
}




void Dialog_pen::on_pushButton_ok_clicked() //вводим заданные параметры
{

    red=ui->spinBox_red->value();
    green=ui->spinBox_green->value();
    blue=ui->spinBox_blue->value();
    alpha=ui->spinBox_alpha->value();

    m_pen.SetStyle(ui->comboBox_penStyle->currentIndex());
    m_pen.SetWidth(ui->spinBox_width->value());
    flag_close=true;
    close();
}




