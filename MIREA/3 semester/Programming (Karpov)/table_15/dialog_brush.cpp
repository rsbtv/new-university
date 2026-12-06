#include "dialog_brush.h"
#include "ui_dialog_brush.h"

Dialog_brush::Dialog_brush(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_brush)
{
    ui->setupUi(this);
    ui->AlphaValue_b->setVisible(false);
    ui->BlueValue_b->setVisible(false);
    ui->GreenValue_b->setVisible(false);
    ui->RedValue_b->setVisible(false);
    ui->labelAlpha_b->setVisible(false);
    ui->labelB_b->setVisible(false);
    ui->labelG_b->setVisible(false);
    ui->labelR_b->setVisible(false);
    ui->selectColor_b->setVisible(false);
    ui->sliderAlpha_b->setVisible(false);
    ui->sliderBlue_b->setVisible(false);
    ui->sliderGreen_b->setVisible(false);
    ui->sliderRed_b->setVisible(false);
}

Dialog_brush::~Dialog_brush()
{
    delete ui;
}
void Dialog_brush::setStyleVisible(bool fl)
{
    styleVisible=fl;
}

void Dialog_brush::setValue(brush_style n_brush)
{   int br_val;
    br_val=n_brush.GetStyle();
    n_brush.GetCol(red,green,blue,alpha);
    ui->sliderRed_b->setValue(red);
    ui->sliderGreen_b->setValue(green);
    ui->sliderBlue_b->setValue(blue);
    ui->sliderAlpha_b->setValue(alpha);
    ui->comboBox_penStyle_b->setCurrentIndex(br_val);

}

int Dialog_brush::getValueRed()
{
    red=ui->sliderRed_b->value();
    return red;
}

int Dialog_brush::getValueGreen()
{
    green=ui->sliderGreen_b->value();
    return green;

}

int Dialog_brush::getValueBlue()
{
    blue=ui->sliderBlue_b->value();
    return blue;

}

int Dialog_brush::getValueAlpha()
{
    alpha=ui->sliderAlpha_b->value();
    return alpha;
}

int Dialog_brush::getValueStyle()
{

    my_st=ui->comboBox_penStyle_b->currentIndex();
    return my_st;
}
void Dialog_brush::on_sliderRed_b_valueChanged(int value)
{

    value=ui->sliderRed_b->value();
    ui->RedValue_b->setNum(value);
}

void Dialog_brush::on_sliderGreen_b_valueChanged(int value)
{
    value=ui->sliderGreen_b->value();
    ui->GreenValue_b->setNum(value);
}

void Dialog_brush::on_sliderBlue_b_valueChanged(int value)
{
    value=ui->sliderBlue_b->value();
    ui->BlueValue_b->setNum(value);
}

void Dialog_brush::on_sliderAlpha_b_valueChanged(int value)
{
    value=ui->sliderAlpha_b->value();
    ui->AlphaValue_b->setNum(value);
}
void Dialog_brush::on_buttonBox_accepted()
{


    red=ui->sliderRed_b->value();
    green=ui->sliderGreen_b->value();
    blue=ui->sliderBlue_b->value();
    alpha=ui->sliderAlpha_b->value();
    my_st=ui->comboBox_penStyle_b->currentIndex();


}

void Dialog_brush::on_comboBox_penStyle_b_currentIndexChanged(int index)
{
    if (ui->comboBox_penStyle_b->currentIndex()>0)
    {
        ui->AlphaValue_b->setVisible(true);
        ui->BlueValue_b->setVisible(true);
        ui->GreenValue_b->setVisible(true);
        ui->RedValue_b->setVisible(true);
        ui->labelAlpha_b->setVisible(true);
        ui->labelB_b->setVisible(true);
        ui->labelG_b->setVisible(true);
        ui->labelR_b->setVisible(true);

        ui->selectColor_b->setVisible(true);
        ui->sliderAlpha_b->setVisible(true);
        ui->sliderBlue_b->setVisible(true);
        ui->sliderGreen_b->setVisible(true);
        ui->sliderRed_b->setVisible(true);
    }
    else {
        ui->AlphaValue_b->setVisible(false);
        ui->BlueValue_b->setVisible(false);
        ui->GreenValue_b->setVisible(false);
        ui->RedValue_b->setVisible(false);
        ui->labelAlpha_b->setVisible(false);
        ui->labelB_b->setVisible(false);
        ui->labelG_b->setVisible(false);
        ui->labelR_b->setVisible(false);

        ui->selectColor_b->setVisible(false);
        ui->sliderAlpha_b->setVisible(false);
        ui->sliderBlue_b->setVisible(false);
        ui->sliderGreen_b->setVisible(false);
        ui->sliderRed_b->setVisible(false);
    }
}
