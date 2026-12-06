#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <iostream>
using namespace std;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow) // конструктор
{
    ui->setupUi(this);
    no_auto_change = true;
    ui->label_ave->clear();
    ui->label_min->clear();
    ui->label_max->clear();

    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);
    ui->spinBox_row->setMaximum(MAX_MAS_SIZE); // ограничение кол-ва строк

    mas_table = nullptr;

    mas_exist=false;
    size_int=sizeof(int);
}

MainWindow::~MainWindow() // деструктор
{
    delete ui;
}

void MainWindow::on_pushButton_addrow_clicked() // добавить строку
{
    ui->spinBox_row->setValue(ui->spinBox_row->value() + 1);
}

void MainWindow::on_pushButton_delrow_clicked() // удалить строку
{
    ui->spinBox_row->setValue(ui->spinBox_row->value() - 1);
}

void MainWindow::on_spinBox_row_valueChanged(int arg1) // изменение числа строк
{
    ui->label_ave->clear();
    ui->label_min->clear();
    ui->label_max->clear();

    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);

    ui->tableWidget->setRowCount(arg1);
}



void MainWindow::on_pushButton_random_clicked() // рандомное заполнение
{
    no_auto_change = false;

    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);

    int row = ui->tableWidget->rowCount(), colum = ui->tableWidget->columnCount();
    int val;


    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < colum; j++)
        {
            if (ui->tableWidget->item(i, j) == nullptr) // проверка сущ-я ячейки
            {
                QTableWidgetItem * ti; // создание указателя
                ti = new QTableWidgetItem; // выделение памяти
                ui->tableWidget->setItem(i, j, ti); // поместили ячейку в таблицу

            }

            ui->tableWidget->item(i, j)->setBackgroundColor(Qt::white);
            val = rand()%201 - 100; // -100 до 100

            ui->tableWidget->item(i, j)->setText(QString::number(val));
        }

    }
    ui->label_ave->clear();
    ui->label_min->clear();
    ui->label_max->clear();


    no_auto_change = true;
}

void MainWindow::on_tableWidget_cellChanged(int row, int column) // если изменилась клетка
{
    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);

    if (no_auto_change)
    {
        ui->label_ave->clear();
        ui->label_min->clear();
        ui->label_max->clear();

        bool flag;

        ui->tableWidget->item(row, column)->text().toInt(&flag);

        if (flag) // если значение в клетке конвертировалось в Int
            ui->tableWidget->item(row, column)->setBackgroundColor(Qt::white);
        else // если значение в клетке не конвертировалось в Int
            ui->tableWidget->item(row, column)->setBackgroundColor(Qt::red);
    }
}



void MainWindow::on_pushButton_max_clicked() // подсчет максимального значения
{
    no_auto_change = false;
    ui->label_max->clear();
    int row = ui->tableWidget->rowCount(), max = 0, zn = 0;
    bool flag, flag_error = false; //флаг для промежуточных вычислений, флаг для проверки на ошибку

    if (ui->tableWidget->item(0, 0) != nullptr) // проверка сущ-я ячейки
    {
        zn = ui->tableWidget->item(0, 0)->text().toInt(&flag);

        if (flag) // если все нормально
        {
            ui->tableWidget->item(0, 0)->setBackgroundColor(Qt::white);
            max = zn;
        }
        else // если случилась ошибка
        {
            if (flag_error == false)
            {
                ui->tableWidget->selectRow(0);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, 0));
            }

            ui->tableWidget->item(0, 0)->setBackgroundColor(Qt::red);
            flag_error = true;
        }
    }
    else // ячейка не существует
    {
        if (flag_error == false)
        {
            ui->tableWidget->selectRow(0);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(0, 0));
        }

        flag_error = true;
        // cоздание
        QTableWidgetItem * ti; // создание указателя
        ti = new QTableWidgetItem; // выделение памяти
        ui->tableWidget->setItem(0, 0, ti); // поместили ячейку в таблицу
        ui->tableWidget->item(0, 0)->setBackgroundColor(Qt::red);
    }



    for (int i = 1; i < row; i++)
    {
        if (ui->tableWidget->item(i, 0) != nullptr) // проверка сущ-я ячейки
        {
            zn = ui->tableWidget->item(i, 0)->text().toInt(&flag);

            if (flag) // если все нормально
            {
                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);

                if (zn > max) // если значение больше максимального
                    max = zn;
            }
            else // если случилась ошибка
            {
                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::red);

                if (flag_error == false)
                {
                    ui->tableWidget->selectRow(i);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
                }

                flag_error = true;
            }
        }
        else // ячейка не существует
        {
            if (flag_error == false)
            {
                ui->tableWidget->selectRow(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
            }

            flag_error = true;
            // cоздание
            QTableWidgetItem * ti; // создание указателя
            ti = new QTableWidgetItem; // выделение памяти
            ui->tableWidget->setItem(i, 0, ti); // поместили ячейку в таблицу
            ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::red);
        }
    }

    if (!flag_error) // если не было ошибки
        ui->label_max->setNum(max);
    else // если что-то не так
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);



    no_auto_change = true;
}

void MainWindow::on_pushButton_min_clicked() // подсчет минимального значения
{
    no_auto_change = false;
    ui->label_min->clear();
    int row = ui->tableWidget->rowCount(), min = 0, zn = 0;
    bool flag, flag_error = false; //флаг для промежуточных вычислений, флаг для проверки на ошибку

    if (ui->tableWidget->item(0, 0) != nullptr) // проверка сущ-я ячейки
    {
        zn = ui->tableWidget->item(0, 0)->text().toInt(&flag);

        if (flag) // если все нормально
        {
            ui->tableWidget->item(0, 0)->setBackgroundColor(Qt::white);
            min = zn;
        }
        else // если случилась ошибка
        {
            ui->tableWidget->item(0, 0)->setBackgroundColor(Qt::red);

            if (flag_error == false)
            {
                ui->tableWidget->selectRow(0);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, 0));
            }

            flag_error = true;
        }
    }
    else // ячейка не существует
    {
        if (flag_error == false)
        {
            ui->tableWidget->selectRow(0);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(0, 0));
        }

        flag_error = true;
        // cоздание
        QTableWidgetItem * ti; // создание указателя
        ti = new QTableWidgetItem; // выделение памяти
        ui->tableWidget->setItem(0, 0, ti); // поместили ячейку в таблицу
        ui->tableWidget->item(0, 0)->setBackgroundColor(Qt::red);
    }



    for (int i = 1; i < row; i++)
    {
        if (ui->tableWidget->item(i, 0) != nullptr) // проверка сущ-я ячейки
        {
            zn = ui->tableWidget->item(i, 0)->text().toInt(&flag);

            if (flag) // если все нормально
            {
                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);
                if (zn < min) // если значение меньше минимального или это первая клетка
                    min = zn;
            }
            else // если случилась ошибка
            {
                if (flag_error == false)
                {
                    ui->tableWidget->selectRow(i);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
                }

                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::red);
                flag_error = true;
            }
        }
        else // ячейка не существует
        {
            flag_error = true;
            // cоздание
            QTableWidgetItem * ti; // создание указателя
            ti = new QTableWidgetItem; // выделение памяти
            ui->tableWidget->setItem(i, 0, ti); // поместили ячейку в таблицу
            ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::red);
        }
    }

    if (!flag_error) // если не было ошибки
        ui->label_min->setNum(min);
    else // если что-то не так
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);


    no_auto_change = true;
}

void MainWindow::on_pushButton_average_clicked() // подсчет среднего значения
{
    no_auto_change = false;
    ui->label_ave->clear();
    int row = ui->tableWidget->rowCount();

    double sum = 0;
    bool flag, flag_error = false; //флаг для промежуточных вычислений, флаг для проверки на ошибку


    for (int i = 0; i < row; i++)
    {
        if (ui->tableWidget->item(i, 0) != nullptr) // проверка сущ-я ячейки
        {
            sum += ui->tableWidget->item(i, 0)->text().toInt(&flag);

            if (flag) // если все нормально
            {
                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);
            }
            else // если случилась ошибка
            {
                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::red);
                if (flag_error == false)
                {
                    ui->tableWidget->selectRow(i);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
                }
                flag_error = true;
            }
        }
        else // ячейка не существует
        {
            if (flag_error == false)
            {
                ui->tableWidget->selectRow(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
            }

            flag_error = true;
            // cоздание
            QTableWidgetItem * ti; // создание указателя
            ti = new QTableWidgetItem; // выделение памяти
            ui->tableWidget->setItem(i, 0, ti); // поместили ячейку в таблицу
            ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::red);
        }
    }

    if (!(flag_error)) // если не было ошибки и хоть что-то посчиталось
        ui->label_ave->setNum(double(sum / row));
    else // если что-то не так
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);


    no_auto_change = true;
}

void MainWindow::on_pushButton_clear_clicked() // очистка (это я просто захотел)
{
    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);
    no_auto_change = false;

    int row = ui->tableWidget->rowCount();

    for (int i = 0; i < row; i++)
    {

        if (ui->tableWidget->item(i, 0) != nullptr) // проверка сущ-я ячейки
        {
            ui->tableWidget->item(i, 0)->setText("");
            ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);
        }
        else
        {
            QTableWidgetItem * ti; // создание указателя
            ti = new QTableWidgetItem; // выделение памяти
            ui->tableWidget->setItem(i, 0, ti); // поместили ячейку в таблицу
            ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);
        }
    }

    ui->label_ave->clear();
    ui->label_min->clear();
    ui->label_max->clear();

    no_auto_change = true;
}



void MainWindow::on_pushButton_sortBubble_clicked() // сортировка пузырек
{
    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);


    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    no_auto_change = false;

    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочности формирования чего-л.

    try
    {
        mas_table = new int[row];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }

    if (gl_flag) // если память выделили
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

    if (gl_flag) // если массив сформирован
    {
        // работа с массивом

        if (row < 100000)
        {
            for (int i = 1; i < row; i++) // сортировка - пузырек
            {
                for (int j = i; j > 0 && mas_table[j - 1] > mas_table[j]; j--) // идем от текущего элемента в начало массива, пока предыдущие элементы больше
                {
                    swap(mas_table[j - 1],mas_table[j]);
                }
            }

            for (int i = 0; i < row; i++) // вывод полученного массива в таблицу
                ui->tableWidget->item(i, 0)->setText(QString::number(mas_table[i]));
        }
        else
        {
             QMessageBox::information(this,"Ошибка","Слишком большое число элементов", QMessageBox::Ok);
        }
    }
    else // если что-то не так
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);
    }

    no_auto_change = true;
}

void MainWindow::on_pushButton_sortGnome_clicked() // cортировка гномья
{
    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    no_auto_change = false;

    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочности формирования чего-л.

    try
    {
        mas_table = new int[row];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }

    if (gl_flag) // если память выделили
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

    if (gl_flag) // если массив сформирован
    {
        // работа с массивом
        // гномья сортировка
        if (row < 100000)
        {
            int i = 1, j = 2; // переменная j для оптимизации, чтобы прыжгать вперёд туда, где он остановился до движения по массиву влево, избегая лишних итераций и сравнений

            while (i < row)
            {
                if (mas_table[i - 1] < mas_table[i]) // если два соседних элемента стоят в правильном порядке
                {
                    i = j;
                    j = j + 1;
                }
                else // если два соседних элемента стоят в неправильном порядке
                {
                    swap(mas_table[i - 1], mas_table[i]); // меняем их местами
                    i--;

                    if (i == 0) // если дошли до конца, то возвращаемся к тому месту, откуда начали идти к началу массива
                    {
                        i = j;
                        j = j + 1;
                    }
                }
            }

            for (int i = 0; i < row; i++) // вывод полученного массива в таблицу
                ui->tableWidget->item(i, 0)->setText(QString::number(mas_table[i]));
        }
        else
        {
            QMessageBox::information(this,"Ошибка","Слишком большое число элементов", QMessageBox::Ok);
        }

    }
    else // если что-то не так
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);
    }


    no_auto_change = true;
}

void MainWindow::on_pushButton_sortBrush_clicked() // сортировка расческа
{
    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    no_auto_change = false;

    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочности формирования чего-л.

    try
    {
        mas_table = new int[row];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }

    if (gl_flag) // если память выделили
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

    if (gl_flag) // если массив сформирован
    {
        // работа с массивом

        // сортировка расческа
        double factor = 1.247330950103979; // фактор уменьшения
        int step = row - 1; // шаг сортировки

        while (step >= 1) // пока шаг не станет равен или меньше 1-цы
        {
            for (int i = 0; i + step < row; i++)
            {
                if (mas_table[i] > mas_table[i + step]) // если элемент больше элемента, находящегося через шаг сортировки, то меняем их местами
                {
                    swap(mas_table[i], mas_table[i + step]);
                }
            }
            step /= factor; // уменьшение шага с каждым проходом цикла
        }


        for (int i = 0; i < row; i++) // вывод полученного массива в таблицу
            ui->tableWidget->item(i, 0)->setText(QString::number(mas_table[i]));

    }
    else // если что-то не так
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);
    }


    no_auto_change = true;
}



bool MainWindow::posled() // проверка на возрастание всех элементов в массиве
{
    bool flag = true;
    int row = ui->tableWidget->rowCount();

    for (int i = 1; i < row; i++)
    {
        if (mas_table[i] < mas_table[i - 1])
            flag = false;
    }



    return flag;
}

void MainWindow::arrmix() // рандомное перемешивание элементов
{
    int row = ui->tableWidget->rowCount();
    for (int i = 0; i < row; ++i)
        swap(mas_table[i], mas_table[rand() % row]);
}

void MainWindow::on_pushButton_sortMonkey_clicked() // сортировка обезьянья
{
    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    no_auto_change = false;

    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочности формирования чего-л.

    try
    {
        mas_table = new int[row];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }

    if (gl_flag) // если память выделили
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

    if (gl_flag) // если массив сформирован
    {
        // работа с массивом

        if (row < 10)
        {
            while (!posled()) // пока массив не будет идти в порядке от меньшего к большему делем рандомные перемены местами
                arrmix();//reshuffle(row, mas_table);

            for (int i = 0; i < row; i++) // вывод полученного массива в таблицу
                ui->tableWidget->item(i, 0)->setText(QString::number(mas_table[i]));

        }
        else
        {
            QMessageBox::information(this,"Ошибка","Большое число элементов в массиве", QMessageBox::Ok);
        }
    }
    else // если что-то не так
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);
    }


    no_auto_change = true;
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
                swap(mas_table[i], mas_table[j]); // сортировка каждой части массива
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

void MainWindow::on_pushButton_sortQuick_clicked() // сортировка быстрая
{
    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    no_auto_change = false;

    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочности формирования чего-л.

    try
    {
        mas_table = new int[row];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }

    if (gl_flag) // если память выделили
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

    if (gl_flag) // если массив сформирован
    {
        // работа с массивом
        quicksort(0, row - 1); // вызов рекурсии для старта быстрой сортировки

        for (int i = 0; i < row; i++) // вывод полученного массива в таблицу
            ui->tableWidget->item(i, 0)->setText(QString::number(mas_table[i]));

    }
    else // если что-то не так
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);
    }


    no_auto_change = true;
}


void MainWindow::line_poisk(int search) // линейный поиск
{
    ui->comboBox_search->clear();

    int index = 0;
    int row = ui->tableWidget->rowCount();
    int kol = 0;

    for (int i = 0; i < row; i++)
    {
        if (mas_table[i] == search)
        {
            ui->comboBox_search->insertItem(index, QString::number(i + 1));

            if (kol > 100000)
            {
                break;
            }

            index++;
            kol++;
        }
    }

    if (kol == 0)
    {
        ui->label_search->setVisible(false);
        ui->comboBox_search->setVisible(false);
        ui->label_search_kol->setVisible(true);
        ui->label_search_kol->setText("Не найдено");
    }
    if (kol > 0 && kol < 100000)
    {
        ui->label_search->setVisible(true);
        ui->comboBox_search->setVisible(true);
        ui->label_search_kol->setVisible(true);
        ui->comboBox_search->setCurrentIndex(0);
        ui->label_search_kol->setText("Количество найденных элементов: " + QString::number(kol));
    }
    if (kol > 100000)
    {
        ui->label_search->setVisible(true);
        ui->comboBox_search->setVisible(true);
        QMessageBox::information(this,"Ошибка","Найдено слишком много элементов", QMessageBox::Ok);
    }
}

void MainWindow::Bin_poisk(int search) // бинарный поиск
{
    ui->comboBox_search->clear();
    ui->label_search->setVisible(true);
    ui->comboBox_search->setVisible(true);

    int index = 0;
    int row = ui->spinBox_row->value();
    int kol = 0;

    int average_index = 0, // переменная для хранения индекса среднего элемента массива
        first_index   = 0, // индекс первого элемента в массиве
        last_index    = row -1; // индекс последнего элемента в массиве

    while (first_index < last_index)
    {
        average_index = first_index + (last_index - first_index) / 2; // меняем индекс среднего значения

        //search <= mas_table[average_index] ? last_index = average_index : first_index = average_index + 1;    // найден ключевой элемент или нет

        if (search <= mas_table[average_index]) // найден ключевой элемент или нет
        {
            last_index = average_index;
        }
        else
        {
            first_index = average_index + 1;
        }
    }

    if (mas_table[last_index] == search)
    {
        while (mas_table[last_index] == search && last_index < row)
        {
            ui->comboBox_search->insertItem(index, QString::number(last_index + 1));
            last_index++;
            index++;
            kol++;

            if (kol > 100000)
            {
                break;
            }
        }
    }

    if (kol == 0)
    {
        ui->label_search->setVisible(false);
        ui->comboBox_search->setVisible(false);
        ui->label_search_kol->setVisible(true);
        ui->label_search_kol->setText("Не найдено");
    }
    if (kol > 0 && kol < 100000)
    {
        ui->label_search->setVisible(true);
        ui->comboBox_search->setVisible(true);
        ui->label_search_kol->setVisible(true);
        ui->comboBox_search->setCurrentIndex(0);
        ui->label_search_kol->setText("Количество найденных элементов: " + QString::number(kol));
    }
    if (kol > 100000)
    {
        QMessageBox::information(this,"Ошибка","Найдено слишком много элементов", QMessageBox::Ok);
    }

}

void MainWindow::on_pushButton_search_clicked() // поиск элементов
{
    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    no_auto_change = false;

    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочности формирования чего-л.

    try
    {
        mas_table = new int[row];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }

    if (gl_flag) // если память выделили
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

    if (gl_flag) // если массив сформирован
    {
        // работа с массивом
        int search = ui->lineEdit_search->text().toInt(&flag);
        if (flag)
        {
            if (posled()) // если массив отсортирован, то используем бинарный поиск
            {
                Bin_poisk(search);
            }
            else // если массив не отсортирован, то используем линейный поиск
            {
                line_poisk(search);
            }
        }
        else
        {
            QMessageBox::information(this,"Ошибка","В поисковую строку введено не число", QMessageBox::Ok);
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);
    }

    no_auto_change = true;

}

void MainWindow::on_comboBox_search_highlighted(const QString &arg1) // хайлайт комбобокса с найденными индексами
{
    int icheika = arg1.toInt() - 1;

    ui->tableWidget->selectRow(icheika);
    ui->tableWidget->scrollToItem(ui->tableWidget->item(icheika, 0));
}

void MainWindow::on_pushButton_delete_clicked() // удаление дубликатов
{
    ui->label_search->setVisible(false);
    ui->comboBox_search->setVisible(false);
    ui->label_search_kol->setVisible(false);

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    no_auto_change = false;

    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочности формирования чего-л.

    try
    {
        mas_table = new int[row];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }

    if (gl_flag) // если память выделили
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

    if (gl_flag) // если массив сформирован
    {
        // работа с массивом
        quicksort(0, row - 1); // вызов рекурсии для старта быстрой сортировки

        int masSize = ui->spinBox_row->value();

        int  i = 0;
        for(int x = 0; x < masSize; x++)
            if(0 == count(mas_table, mas_table+i, mas_table[x]))
                mas_table[i++] = mas_table[x];


        ui->spinBox_row->setValue(i);


        for (int ii = 0; ii < i; ii++) // вывод полученного массива в таблицу
            ui->tableWidget->item(ii, 0)->setText(QString::number(mas_table[ii]));


    }
    else // если что-то не так
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения или незаполненные клетки", QMessageBox::Ok);
    }


    no_auto_change = true;

}

void MainWindow::on_pushButton_zapolnit_clicked()
{
    no_auto_change = false;

    int row = ui->tableWidget->rowCount();
    bool flag = true;
    int zn = ui->lineEdit_search->text().toInt(&flag);

    if (flag)
    {
        for (int i = 0; i < row; i++)
        {
            if (ui->tableWidget->item(i, 0) != nullptr) // проверка сущ-я ячейки
            {
                ui->tableWidget->item(i, 0)->setText(QString::number(zn));
                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);

            }
            else // ячейка не существует
            {

                // cоздание
                QTableWidgetItem * ti; // создание указателя
                ti = new QTableWidgetItem; // выделение памяти
                ui->tableWidget->setItem(i, 0, ti); // поместили ячейку в таблицу
                ui->tableWidget->item(i, 0)->setText(QString::number(zn));
                ui->tableWidget->item(i, 0)->setBackgroundColor(Qt::white);

            }
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","В строку введено не число", QMessageBox::Ok);
    }

    no_auto_change = true;
}

void MainWindow::on_pushButton_saveTXT_clicked() // сохранить в текстовый файл
{
    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочной формировки чего-л.

    for (int i = 0; i < row; i++)
    {
        if (ui->tableWidget->item(i, 0) == nullptr) // проверка существования ячейки
        {
            if (!flag_error)
            {
                ui->tableWidget->selectRow(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
            }
            flag_error = true;

            gl_flag = false; // если ячейка без значений
            QTableWidgetItem * ti; // создание указателя
            ti = new QTableWidgetItem; // выделение памяти

            ui->tableWidget->setItem(i, 0, ti); // поместили ячейку в таблицу
            ui->tableWidget->item(i, 0)->setBackground(Qt::red);
        }
        else // если существует
        {
            ui->tableWidget->item(i, 0)->text().toInt(&flag);

            if (flag)
            {
                ui->tableWidget->item(i, 0)->setBackground(Qt::white);
            }
            else
            {
                if (!flag_error)
                {
                    ui->tableWidget->selectRow(i);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
                }
                flag_error = true;

                gl_flag = false; // если ячейка без значений

                ui->tableWidget->item(i, 0)->setBackground(Qt::red);
            }
        }
    }

    if (gl_flag)
    {
        QString filename;
        filename = QFileDialog::getSaveFileName(this, "Сохранить в формате TXT", "C:\\Users\\student\\Documents", "Text files (*.txt)");

        if (filename.isEmpty())
        {
            QMessageBox::information(this, "Ошибка", "Файл не выбран.", QMessageBox::Ok);
        }
        else
        {
            QFile file;
            file.setFileName(filename);
            file.open(QFile::WriteOnly);

            QString str;
            int size = ui->spinBox_row->value();
            str.setNum(size);
            str.append("\n"); // добавляем перевод строки

            file.write(str.toUtf8());

            for (int i=0; i < size; i++)
            {
                if (ui->tableWidget->item(i,0)==nullptr)
                {
                    QTableWidgetItem * ti;
                    ti = new QTableWidgetItem;
                    ui->tableWidget->setItem(i,0,ti);
                }
                str = ui->tableWidget->item(i,0)->text();
                str.append("\n"); // добавляем перевод строки

                file.write(str.toUtf8());
            }

            file.close();
        }
    }
    else
    {
        QMessageBox::information(this, "Ошибка", "Таблица содержит пустые ячейки/не целочисленные данные", QMessageBox::Ok);
    }
}

void MainWindow::on_pushButton_openTXT_clicked() // открыть из текстового файла
{

    //on_pushButton_clear_clicked();

    QString filename;
    filename = QFileDialog::getOpenFileName(this, "Открыть в формате TXT", "C:\\Users\\student\\Documents", "Text files (*.txt)");

    if (filename.isEmpty())
    {
        QMessageBox::information(this, "Ошибка", "Файл не выбран.", QMessageBox::Ok);
    }
    else
    {
        QFile file;
        file.setFileName(filename);
        file.open(QIODevice::ReadOnly);

        QString str;
        QByteArray ba;
        int size;
        bool flag;

        ba = file.readLine();
        str.clear();
        str.append(ba);
        str.remove("\n"); //удаляем перенос строки
        size = str.toInt(&flag);

        if(!flag || size <= 0 || size > MAX_MAS_SIZE)
        {
            QMessageBox::information(this, "Ошибка", "Неверный формат файла", QMessageBox::Ok);
            return;
        }
        else
        {
            //очищаем, что есть
            delete [] mas_table;
            mas_table=nullptr;

            no_auto_change = false;

            int row = size;
            bool gl_flag = true; // признак успешного формирования массива


            try
            {
                mas_table = new int[row];
            }
            catch (std::bad_alloc&)
            {
                QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
                gl_flag = false;
            }

            if (gl_flag) // если память выделили
            {
                bool flag = true;

                for (int i=0; i < size; i++)
                {

                    ba = file.readLine();
                    str.clear();
                    str.append(ba);
                    str.remove("\n"); //удаляем перевод строки
                    str.toInt(&flag);

                    if (!flag || ((i == size-1) && !file.atEnd()))
                    {
                        QMessageBox::information(this, "Ошибка", "Неверный формат файла", QMessageBox::Ok);
                        file.close();
                        return;
                    }
                    else
                    {
                        mas_table[i] = str.toInt();
                    }
                }

                on_pushButton_clear_clicked();
                ui->spinBox_row->setValue(size);

                for (int i=0; i < size; i++)
                {
                    if (ui->tableWidget->item(i,0)==nullptr)
                    {
                        QTableWidgetItem * ti;
                        ti = new QTableWidgetItem;
                        ui->tableWidget->setItem(i,0,ti);
                    }

                    ui->tableWidget->item(i, 0)->setText(QString::number(mas_table[i]));
                }
            }
        }
        file.close();
    }
}

void MainWindow::on_pushButton_saveBIN_clicked() // сохранить в формате BIN
{
    int row = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочной формировки чего-л.

    for (int i = 0; i < row; i++)
    {
        if (ui->tableWidget->item(i, 0) == nullptr) // проверка существования ячейки
        {
            if (!flag_error)
            {
                ui->tableWidget->selectRow(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
            }
            flag_error = true;

            gl_flag = false; // если ячейка без значений
            QTableWidgetItem * ti; // создание указателя
            ti = new QTableWidgetItem; // выделение памяти

            ui->tableWidget->setItem(i, 0, ti); // поместили ячейку в таблицу
            ui->tableWidget->item(i, 0)->setBackground(Qt::red);
        }
        else // если существует
        {
            ui->tableWidget->item(i, 0)->text().toInt(&flag);

            if (flag)
            {
                ui->tableWidget->item(i, 0)->setBackground(Qt::white);
            }
            else
            {
                if (!flag_error)
                {
                    ui->tableWidget->selectRow(i);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 0));
                }
                flag_error = true;

                gl_flag = false; // если ячейка без значений

                ui->tableWidget->item(i, 0)->setBackground(Qt::red);
            }
        }
    }

    if (gl_flag)
    {
        QString filename;
        filename = QFileDialog::getSaveFileName(this, "Сохранить в формате BIN", "C:\\Users\\student\\Documents", "Binary files (*.bin)");

        if (filename.isEmpty())
        {
            QMessageBox::information(this, "Ошибка", "Файл не выбран.", QMessageBox::Ok);
        }
        else
        {
            QFile file;
            file.setFileName(filename);
            file.open(QIODevice::WriteOnly);

            char * mas;
            int size_int = sizeof(int);
            mas = new char[size_int];

            int size = ui->spinBox_row->value();
            memcpy(mas,&size,size_t(size_int));
            file.write(mas, size_int);

            for (int i=0; i < size; i++)
            {
                if (ui->tableWidget->item(i,0)==nullptr)
                {
                    QTableWidgetItem * ti;
                    ti = new QTableWidgetItem;
                    ui->tableWidget->setItem(i,0,ti);
                }
                int tmp=ui->tableWidget->item(i,0)->text().toInt();
                memcpy(mas,&tmp,size_t(size_int));
                file.write(mas, size_int);
            }

            file.close();
            delete [] mas;
        }
    }
    else
    {
        QMessageBox::information(this, "Ошибка", "Таблица содержит пустые ячейки/не целочисленные данные", QMessageBox::Ok);
    }
}

void MainWindow::on_pushButton_openBIN_2_clicked() // открыть в формате BIN
{
    //on_pushButton_clear_clicked();

    QString filename;
    filename = QFileDialog::getOpenFileName(this, "Открыть в формате BIN", "C:\\Users\\student\\Documents", "Binary files (*.bin)");

    if (filename.isEmpty())
    {
        QMessageBox::information(this, "Ошибка", "Файл не выбран.", QMessageBox::Ok);
    }
    else
    {
        QFile file;
        file.setFileName(filename);
        file.open(QIODevice::ReadOnly);

        char * mas;
        int size_int = sizeof(int);
        mas = new char[size_int];
        int size, tmp;
        file.read(mas,size_int);
        memcpy(&size,mas,size_t(size_int));

        if (size <= 0 || size > MAX_MAS_SIZE || size == NULL)
        {
            QMessageBox::information(this, "Ошибка", "Возникла ошибка при чтении бинарного файла", QMessageBox::Ok);
            file.close();
            delete [] mas;
            return;
        }
        else
        {
            if ( (size*size_int) != (file.size() - size_int) )
            {
                QMessageBox::information(this, "Ошибка", "Возникла ошибка при чтении бинарного файла", QMessageBox::Ok);
                file.close();
                delete [] mas;
                return;
            }
            else
            {
                //очищаем, что есть
                delete [] mas_table;
                mas_table=nullptr;

                no_auto_change = false;

                int row = size;
                bool gl_flag = true; // признак успешного формирования массива

                try
                {
                    mas_table = new int[row];
                }
                catch (std::bad_alloc&)
                {
                    QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
                    file.close();
                    delete [] mas;
                    gl_flag = false;
                }

                if (gl_flag) // если память выделили
                {

                    for (int i = 0; i < (file.size() / size_int) - 1; i++)
                    {
                        if (file.atEnd())
                        {
                            QMessageBox::information(this, "Ошибка", "Возникла ошибка при чтении бинарного файла", QMessageBox::Ok);
                            file.close();
                            delete [] mas;
                            return;
                        }

                        file.read(mas,size_int);

                        memcpy(&tmp,mas,size_t(size_int));
                        mas_table[i] = tmp;
                    }

                    on_pushButton_clear_clicked();
                    ui->spinBox_row->setValue(size);

                    for (int i=0; i < size; i++)
                    {
                        if (ui->tableWidget->item(i,0)==nullptr)
                        {
                            QTableWidgetItem * ti;
                            ti = new QTableWidgetItem;
                            ui->tableWidget->setItem(i,0,ti);
                        }

                        ui->tableWidget->item(i, 0)->setText(QString::number(mas_table[i]));
                    }
                }
            }
        }
        file.close();
        delete [] mas;
    }
}
