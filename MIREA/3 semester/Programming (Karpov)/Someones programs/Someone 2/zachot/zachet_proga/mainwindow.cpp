#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : // конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Проверка строк");

    ui->label_result->hide();
}

MainWindow::~MainWindow() // деструктор
{
    delete ui;
}

void MainWindow::on_pushButton_clicked() // нажали на кнопку
{
    if (!ui->lineEdit_str1->text().isEmpty() && !ui->lineEdit_str2->text().isEmpty()) //проверяем строки на пустоту
    {
        ui->label_result->show(); //показываем результат, так как обе строки не пустые

        my_class cl;

        cl.set_str(ui->lineEdit_str1->text());
        cl.set_str2(ui->lineEdit_str2->text());
        if (cl.check(ui->lineEdit_str1->text(), ui->lineEdit_str2->text()))
        {
            ui->label_result->setText("Совпадают");
        }
        else {
            ui->label_result->setText("Не совпадают");
        }
    }

    else
    {
        QMessageBox::information(this, "Ошибка", "Присутствуют пустые строки", QMessageBox::Ok);
    }
}

void MainWindow::on_lineEdit_str1_textChanged(const QString &arg1) //поменяли текст первой строки
{
    Q_UNUSED(arg1);
    ui->label_result->hide();
}

void MainWindow::on_lineEdit_str2_textChanged(const QString &arg1) //поменяли текст второй строки
{
    Q_UNUSED(arg1);
    ui->label_result->hide();
}

void MainWindow::on_lineEdit_str1_returnPressed() //нажали Enter при фокусе на первой строке
{
    if (!ui->lineEdit_str1->text().isEmpty()) //первая строка не пустая
    {
       if (ui->lineEdit_str2->text().isEmpty()) //не пустая первая, но пустая вторая
        {
            ui->lineEdit_str2->setFocus();
        }
        else //обе не пустые, можно переходить на кнопку
        {
            ui->pushButton->click();
        }
    }
}

void MainWindow::on_lineEdit_str2_returnPressed() //нажали Enter при фокусе на второй строке
{
    if (!ui->lineEdit_str2->text().isEmpty()) //вторая не пустая
    {
        if (!ui->lineEdit_str1->text().isEmpty()) //обе не пустые - жмем кнопку
        {
            ui->pushButton->click();
        }
        else //вторая не пустая, первая пустая - переходим к первой
        {
           ui->lineEdit_str1->setFocus();
        }
    }

}
