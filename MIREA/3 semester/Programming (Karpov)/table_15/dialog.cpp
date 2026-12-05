#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog)
{
    ui->setupUi(this);
    int value=ui->sliderWidth->value();
    ui->label_widthval->setNum(value);

    ui->sliderAlpha->setValue(255);
    ui->AlphaValue->setNum(255);
//    ui->sliderWidth->setVisible(false);
//    ui->label_width->setVisible(false);
//    ui->label_widthval->setVisible(false);





}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::setStyleVisible(bool fl)
{
    styleVisible=fl;
}

void Dialog::setValue(pen n_pen)
{   int st_val, w_val;
    st_val=n_pen.GetStyle();
    w_val=n_pen.GetWidth();
    n_pen.GetCol(red,green,blue,alpha);
    ui->sliderRed->setValue(red);
    ui->sliderGreen->setValue(green);
    ui->sliderBlue->setValue(blue);
    ui->sliderAlpha->setValue(alpha);
    ui->comboBox_penStyle->setVisible(styleVisible);


    ui->label_6->setVisible(styleVisible);
    ui->comboBox_penStyle->setCurrentIndex(st_val);
    ui->sliderWidth->setValue(w_val);

}

void Dialog::on_sliderRed_valueChanged(int value)
{

    value=ui->sliderRed->value();
    ui->RedValue->setNum(value);
}

void Dialog::on_sliderGreen_valueChanged(int value)
{
    value=ui->sliderGreen->value();
    ui->GreenValue->setNum(value);
}

void Dialog::on_sliderBlue_valueChanged(int value)
{
    value=ui->sliderBlue->value();
    ui->BlueValue->setNum(value);
}

void Dialog::on_sliderAlpha_valueChanged(int value)
{
    value=ui->sliderAlpha->value();
    ui->AlphaValue->setNum(value);
}

void Dialog::on_buttonBox_accepted()
{


    red=ui->sliderRed->value();
    green=ui->sliderGreen->value();
    blue=ui->sliderBlue->value();
    alpha=ui->sliderAlpha->value();
    my_style=ui->comboBox_penStyle->currentIndex();
    my_width=ui->sliderWidth->value();


}

void Dialog::on_sliderWidth_valueChanged(int value)
{
    value=ui->sliderWidth->value();
    ui->label_widthval->setNum(value);
}
void Dialog::setWidthVisible(bool fl)
{ widthVisible=fl;
}

void Dialog::hideWidth()
{
    ui->sliderWidth->hide();
}

void Dialog::on_comboBox_penStyle_currentIndexChanged()
{
    if (ui->comboBox_penStyle->currentIndex()>0)
    {
        ui->sliderWidth->setVisible(true);
        ui->label_width->setVisible(true);
        ui->label_widthval->setVisible(true);
    }
    else {
        ui->sliderWidth->setVisible(false);
        ui->label_width->setVisible(false);
        ui->label_widthval->setVisible(false);
    }
}
