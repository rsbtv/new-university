#include "dialog_mode.h"
#include "ui_dialog_mode.h"

Dialog_mode::Dialog_mode(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_mode)
{
    ui->setupUi(this);
}

Dialog_mode::~Dialog_mode()
{
    delete ui;
}

void Dialog_mode::on_pushButton_Enter_clicked()
{
    if (ui->lineEdit_Login->text() == "postgres" and ui->lineEdit_Password->text() == "12345678") {
        setBool(true);
        close();
    }
    else {
        QMessageBox::information(this, "Ошибка!", "Неверный логин или пароль", QMessageBox::Ok);
    }
}

void Dialog_mode::setBool(bool enter)
{
    admin = enter;
}

bool Dialog_mode::getBool()
{
    return admin;
}
