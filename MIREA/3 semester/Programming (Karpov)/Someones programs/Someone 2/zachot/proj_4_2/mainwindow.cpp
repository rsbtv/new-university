#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : // конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    cur_max = 0;
}

MainWindow::~MainWindow() // деструктор
{
    delete ui;
}

void MainWindow::on_pushButton_addnew_clicked() // добавление нового пароля
{

    if (ui->lineEdit_res->text().isEmpty())
    {
        QMessageBox::information(this, "Ошибка", "Поле ресурса пусто", QMessageBox::Ok);
        return;
    }

    if (ui->lineEdit_pas->text().isEmpty())
    {
        QMessageBox::information(this, "Ошибка", "Поле пароля пусто", QMessageBox::Ok);
        return;
    }



    password_saver.add_elem( ui->lineEdit_res->text() , ui->lineEdit_pas->text() );

    cur_max++;
}

void MainWindow::on_spinBox_valueChanged(int arg1) // переключение между элементами
{
    if (arg1 <= cur_max)
    {
        QString n_pas = password_saver.get_elem_pass(arg1);
        QString n_res = password_saver.get_elem_res(arg1);

        ui->lineEdit_res->setText(n_res);
        ui->lineEdit_pas->setText(n_pas);
    }
    else
    {
        QMessageBox::information(this, "Ошибка", "Достигнут максимальный элемент", QMessageBox::Ok);
        ui->spinBox->setValue(cur_max);
    }
}

void MainWindow::on_pushButton_change_clicked() // сохранить изменения элемента
{
    int el = ui->spinBox->value();

    if (el != cur_max)
    {
        if (ui->lineEdit_res->text().isEmpty())
        {
            QMessageBox::information(this, "Ошибка", "Поле ресурса пусто", QMessageBox::Ok);
            return;
        }

        if (ui->lineEdit_pas->text().isEmpty())
        {
            QMessageBox::information(this, "Ошибка", "Поле пароля пусто", QMessageBox::Ok);
            return;
        }

        password_saver.change_elem( ui->lineEdit_res->text() , ui->lineEdit_pas->text() , el);
    }
}

void MainWindow::on_pushButton_delete_clicked() // кнопка удаления элемента
{
    int el = ui->spinBox->value();

    password_saver.delete_elem(el);

    on_spinBox_valueChanged(el);

    cur_max--;
}
