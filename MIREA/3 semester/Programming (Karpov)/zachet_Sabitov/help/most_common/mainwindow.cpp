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

void MainWindow::quicksort(int first, int last) // рекурсивная функция для быстрой сортировки
{
    int i = first, j = last, x = mas_table[(first + last) / 2]; // опорные элементы

    do{
        // разбиение массива на две части : все элементы из одной части не превосходят любого элемента из другой части
        while (mas_table[i] < x)
            i++;
        while (mas_table[j] > x)
            j--;

        if (i <= j)
        {
            if (mas_table[i] > mas_table[j])
            {
                std::swap(mas_table[i], mas_table[j]); // сортировка каждой части массива
            }
            i++;
            j--;
        }

    } while (i <= j);

    if (i < last)
        quicksort(i, last);
    if (first < j)
        quicksort(first, j);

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
                }
            }
        }
    }

    if (gl_flag)
    {
        if (row == 1)
        {
            ui->label_otv->setText(QString::number(mas_table[0]));
        }
        else
        {
            quicksort(0, row - 1);

            int max_kol = 1;
            int max_elem = mas_table[0];

            int kol = 1;
            int elem = mas_table[0];


            for (int i = 1; i <= row; i++)
            {
                if (mas_table[i] != elem)
                {
                    if (kol >= max_kol)
                    {
                        max_kol = kol;
                        max_elem = elem;
                    }

                    elem = mas_table[i];
                    kol = 1;
                }
                else
                {
                    kol++;
                }
            }

            ui->label_otv->setText(QString::number(max_elem));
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
