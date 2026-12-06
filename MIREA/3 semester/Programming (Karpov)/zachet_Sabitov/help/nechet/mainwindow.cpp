#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    mas_table = nullptr;
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    int row = ui->tableWidget->rowCount();

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    int gl_flag = true, flag_error = false;


    try
    {
        mas_table = new int[row];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }

    if (gl_flag)
    {

        for (int i = 0; i < row; i++)
        {
            if (ui->tableWidget->item(i, 0) == nullptr) // если ячейка не существует
            {
                gl_flag=false; //как минимум одна ячейка не определена
                QTableWidgetItem * ti; //создали указатель
                ti = new QTableWidgetItem; //выделили память
                ui->tableWidget->setItem(i, 0, ti); //поместили ячейку в таблицу
                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::red);
                ui->label_otv->setText("в ячейках есть ошибка");
                if (!flag_error)
                {
                    ui->tableWidget->selectRow(i);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
                }
                flag_error = true;
            }
            else
            {
                bool flag;
                mas_table[i] = ui->tableWidget->item(i, 0)->text().toInt(&flag);

                if (flag) // если конвертировалось в число
                {
                    ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);
                }
                else // если не конвертировалось в число
                {
                    if (!flag_error)
                    {
                        ui->tableWidget->selectRow(i);
                        ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
                    }

                    flag_error = true;
                    gl_flag=false; //как минимум одна ячейка содержит ошибочные данные
                    ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::red);
                    ui->label_otv->setText("в ячейках есть ошибка");
                }
            }
        }
    }

    if (gl_flag)
    {
        int sum = 0;

        if (row > 1)
        {

            for (int i = 1; i < ((row%2==0) ? row:row-1); i = i + 2)
            {
                sum = sum + mas_table[i];
            }

            ui->label_otv->setNum(sum);
        }
        else
        {
            ui->label_otv->setText("в массиве только 0й элемент");
        }

    }
}

void MainWindow::on_spinBox_valueChanged(int arg1)
{
    ui->tableWidget->setRowCount(arg1);
    ui->label_otv->clear();
}

void MainWindow::on_pushButton_rand_clicked()
{
    int row = ui->tableWidget->rowCount();
    ui->label_otv->clear();
    for (int i = 0; i < row; i++)
    {
        if (ui->tableWidget->item(i, 0) == nullptr) // проверка сущ-я ячейки
        {
            QTableWidgetItem * ti; // создание указателя
            ti = new QTableWidgetItem; // выделение памяти
            ui->tableWidget->setItem(i, 0, ti); // поместили ячейку в таблицу

        }

        ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);
        int val = rand()%201 - 100; // -100 до 100

        ui->tableWidget->item(i, 0)->setText(QString::number(val));


    }
}

void MainWindow::on_tableWidget_cellChanged(int row)
{
    bool flag = false;
    ui->tableWidget->item(row, 0)->text().toInt(&flag);

    if (flag) // если значение в клетке конвертировалось в Int
        ui->tableWidget->item(row, 0)->setBackgroundColor(Qt::white);
    else // если значение в клетке не конвертировалось в Int
        ui->tableWidget->item(row, 0)->setBackgroundColor(Qt::red);

    ui->label_otv->clear();
}
