#include "dialog_table.h"
#include "ui_dialog_table.h"

dialog_table::dialog_table(QWidget *parent) : //конструктор
    QDialog(parent),
    ui(new Ui::dialog_table)
{
    ui->setupUi(this);
    this->setWindowTitle("Координаты точек");
    flag_exit = false;
    mas = nullptr;
}

dialog_table::~dialog_table() //деструктор
{
    delete ui;
}

void dialog_table::SetMas(int *m, int size) //установка массива
{
    if (m != nullptr)
    {
        ui->spinBox_row->setValue(size);

        for (int i = 0; i < size; i++)
        {
            if (ui->tableWidget->item(i, 0) == nullptr)
            {
                QTableWidgetItem * ti;
                ti = new QTableWidgetItem;
                ui->tableWidget->setItem(i, 0, ti);
            }

            if (ui->tableWidget->item(i, 1) == nullptr)
            {
                QTableWidgetItem * ti;
                ti = new QTableWidgetItem;
                ui->tableWidget->setItem(i, 1, ti);
            }

            ui->tableWidget->item(i, 0)->setText(QString::number(m[i ]));
            ui->tableWidget->item(i, 1)->setText(QString::number(m[i + size]));
        }
    }
}

void dialog_table::GetMas(int *&m, int &size) // вызываем массив
{
    size = ui->spinBox_row->value();

    m = new int [size * 2];

    for (int i = 0; i < size; i++)
    {
        m[i] =  ui->tableWidget->item(i,0)->text().toInt();
        m[i + size] = ui->tableWidget->item(i, 1)->text().toInt();
    }
}

bool dialog_table::GetExitFlag()//получение флага выхода
{
    return flag_exit;
}

void dialog_table::on_spinBox_row_valueChanged(int arg1) //изменено значение в спинбоксе кол-ва рядов
{
     ui->tableWidget->setRowCount(arg1);
}



void dialog_table::on_tableWidget_cellChanged(int row, int column) //изменена ячейка
{
    if (no_auto_change)
    {
        bool flag;

        int x = ui->tableWidget->item(row, column)->text().toInt(&flag);

        if (flag && x>=0) // если значение в клетке конвертировалось в Int
            ui->tableWidget->item(row, column)->setBackground(Qt::white);
        else // если значение в клетке не конвертировалось в Int
            ui->tableWidget->item(row, column)->setBackground(Qt::red);
    }
}


void dialog_table::on_pushButton_addRow_clicked() //добавить строку
{
    ui->spinBox_row->setValue(ui->spinBox_row->value()+1);

}


void dialog_table::on_pushButton_delRow_clicked() //удалить строку
{
    ui->spinBox_row->setValue(ui->spinBox_row->value()-1);

}


void dialog_table::on_pushButton_random_clicked() //заполнение рандомными числами
{
    int row = ui->tableWidget->rowCount();
    int val;
    no_auto_change = false;

    for (int i=0; i < row; i++)
    {
        if (ui->tableWidget->item(i,0) == nullptr) //проверка существования ячейки
        {//не существует
            //создаем ячейку
            QTableWidgetItem * ti; //создали указатель
            ti = new QTableWidgetItem; //выделили память
            ui->tableWidget->setItem(i, 0, ti); //поместили ячейку в таблицу
        }
        if (ui->tableWidget->item(i,1) == nullptr) //проверка существования ячейки
        {//не существует
            //создаем ячейку
            QTableWidgetItem * ti; //создали указатель
            ti = new QTableWidgetItem; //выделили память
            ui->tableWidget->setItem(i, 1, ti); //поместили ячейку в таблицу
        }
        val = rand()%799+1;
        ui->tableWidget->item(i, 0)->setBackground(Qt::white);
        ui->tableWidget->item(i, 0)->setText(QString::number(val));
        val = rand()%599+1;
        ui->tableWidget->item(i, 1)->setBackground(Qt::white);
        ui->tableWidget->item(i, 1)->setText(QString::number(val));
    }
    no_auto_change = true;
}


void dialog_table::on_pushButton_draw_clicked() //нажата кнопка нарисовать
{
    no_auto_change = false;

    int size = ui->tableWidget->rowCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true; // признак успешного формирования массива
    bool flag_error = false; // признак ошибочности формирования ячейки

    delete [] mas;
    mas=nullptr;

    mas = new int[2*size];

    // форм-е массива
    for (int i = 0; i < size; i++)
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
            mas[i] = ui->tableWidget->item(i, 0)->text().toInt(&flag);

            int x = ui->tableWidget->item(i, 0)->text().toInt(&flag);

            if (flag && x>=0)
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


        if (ui->tableWidget->item(i, 1) == nullptr) // проверка существования ячейки
        {
            if (!flag_error)
            {
                ui->tableWidget->selectRow(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 1));
            }
            flag_error = true;

            gl_flag = false; // если ячейка без значений
            QTableWidgetItem * ti; // создание указателя
            ti = new QTableWidgetItem; // выделение памяти

            ui->tableWidget->setItem(i, 1, ti); // поместили ячейку в таблицу
            ui->tableWidget->item(i, 1)->setBackground(Qt::red);
        }
        else // если существует
        {
            mas[i+size] = ui->tableWidget->item(i, 1)->text().toInt(&flag);

            int x = ui->tableWidget->item(i, 1)->text().toInt(&flag);

            if (flag && x>=0)
            {
                ui->tableWidget->item(i, 1)->setBackground(Qt::white);
            }
            else
            {
                if (!flag_error)
                {
                    ui->tableWidget->selectRow(i);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i, 1));
                }
                flag_error = true;

                gl_flag = false; // если ячейка без значений
                ui->tableWidget->item(i, 1)->setBackground(Qt::red);
            }
        }
    }

    if (gl_flag) // если массив сформирован
    {
        flag_exit = true;
        this->close();
    }
    else // если что-то не так
    {
        flag_exit = false;
        QMessageBox::information(this,"Ошибка","Таблица содержит некорректные значения", QMessageBox::Ok);
    }
    no_auto_change = true;
}


void dialog_table::on_pushButton_cancel_clicked() //нажата кнопка отмены
{
    close();
}


void dialog_table::on_pushButton_clear_clicked()
{
    //int row = ui->tableWidget->rowCount();
    //int column = ui->tableWidget->columnCount();
    ui->tableWidget->setRowCount(1);
    ui->spinBox_row->setValue(1);
    ui->tableWidget->item(0,0)->setText(QString::number(0));
    ui->tableWidget->item(0,1)->setText(QString::number(0));

}

