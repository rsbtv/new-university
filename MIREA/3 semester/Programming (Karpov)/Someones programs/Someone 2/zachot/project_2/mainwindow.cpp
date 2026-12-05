#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : // конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow() // деструктор
{
    delete ui;
}

void MainWindow::on_pushButton_clicked() // нажали на кнопку
{
    if (!ui->lineEdit_str->text().isEmpty() && !ui->lineEdit_simv->text().isEmpty())
    {
        my_class cl;

        cl.set_str(ui->lineEdit_str->text());
        cl.set_str2(ui->lineEdit_simv->text());
        if (cl.search(ui->lineEdit_str->text(),ui->lineEdit_simv->text()))
        {
            ui->label_output->setText("Совпадают");
        }
        else {
            ui->label_output->setText("Не совпадают");
        }


    }
    else
    {
        QMessageBox::information(this, "Ошибка", "Неверный ввод данных", QMessageBox::Ok);
    }
}
