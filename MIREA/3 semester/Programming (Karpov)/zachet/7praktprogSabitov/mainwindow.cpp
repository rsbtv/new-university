#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h> //подключаем библиотеки
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    no_auto_change = true; //ручной ввод
    ui->label_Max->hide(); //прячем лейбл максимума
    ui->label_Min->hide();  //прячем лейбл минимума
    ui->label_Sum->hide();  //прячем лейбл суммы
    ui->label_Avg->hide();  //прячем лейбл среднего
    ui->label_Error->hide();//прячем лейбл ошибки
    ui->spinBox_Col->setMaximum(MAX_MAS_SIZE);//устанавливаем максимум для спинбокса

}

MainWindow::~MainWindow()
{
    delete ui;
}





void MainWindow::on_pushButton_Sum_clicked() //нажата кнопка суммы
{
    no_auto_change=false; //ручной ввод
    int column = ui->tableWidget->columnCount();//кол-во столбцов
    int sum=0; //изначальное значение суммы
    bool flag;
    bool isError=false;//ошибок нет
    bool flag_error = false;

    for (int j=0; j<column; j++) //проходим по ячейкам
        if (ui->tableWidget->item(0,j)!=nullptr)//проверяем существования ячейки
        {// ячейка существует
            sum+=ui->tableWidget->item(0,j)->text().toInt(&flag);//вычисление суммы
            if (!flag)//если в ячейке не int
            {

                //QTableWidgetItem *item = ui->tableWidget->item(0,j);
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");//выводим ошибку в лейбл
                if (flag_error == false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;
//                for (int first_error=0; first_error<10; first_error+=100 )
//                {
//                    ui->tableWidget->editItem(ui->tableWidget->item(0,j));
//                    //first_error+=100;
//                    ui->tableWidget->scrollToItem(item);
//                }


                //установка цвета палитры
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
                //очищаем все значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();


                isError=true;//есть ошибка
            }
        }
        else
        {//не существует
            //создаём
            QTableWidgetItem * ti;//выделяем память
            ti = new QTableWidgetItem;
            ui->tableWidget->setItem(0,j,ti);
            ui->tableWidget->item(0,j)->setBackground(Qt::red);//окраска ячейки
            ui->label_Error->show(); //показываем лейбл ошибки
            ui->label_Error->setText("Ошибка в ячейке"); //выводим ошибку в лейбл
            if (flag_error == false)
            {
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
            }
            //окраска лейбла
            QPalette pal = ui->label_Error->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_Error->setPalette(pal);
            //очищаем значения при ошибке
            ui->label_Sum->clear();
            ui->label_Min->clear();
            ui->label_Max->clear();
            ui->label_Avg->clear();


            isError=true; //есть ошибка
        }
    //выводим значение при отсутствии ошибок
    if (!isError)
    {
        ui->label_Error->clear(); //очищаем лейбл ошибки
        ui->label_Sum->show(); //показываем лейбл суммы
        ui->label_Sum->setNum(sum); //выводим сумму в лейбл

    }

    no_auto_change=true; // не ручной ввод
}

void MainWindow::on_pushButton_Random_clicked() //заполнение случайными значениями
{
    int colum=ui->tableWidget->columnCount(); //считывание кол-ва столбцов
    int val; //ввод переменных
    for (int j=0; j<colum;j++) //проходимся по ячейкам
    {
        if (ui->tableWidget->item(0,j)==nullptr) //не существует
        {
            QTableWidgetItem * ti; //создали указатель
            ti=new QTableWidgetItem; //выделили память
            ui->tableWidget->setItem (0,j,ti); //поместили ячейку в таблицу
        }
        ui->tableWidget->item(0,j)->setBackground(Qt::white); //окрашиваем фон ячейки
        val=rand()%201-100; //от -100 до 100
        ui->tableWidget->item(0,j)->setText(QString::number(val)); //устанавливаем значения в ячейке
    }
    no_auto_change=true; //не ручной ввод
    ui->label_Error->clear();
    ui->label_Error->hide();
}


void MainWindow::on_tableWidget_cellChanged(int row, int column) //изменили ячейку
{
    if (no_auto_change) //если не ручной ввод
    {
        bool flag;
        ui->tableWidget->item(row,column)->text().toInt(&flag); //ссчитываение значейки с ячейки
        if  (flag)
            ui->tableWidget->item(row,column)->setBackground(Qt::white); //ячейка окрашивается в белый
        else
            ui->tableWidget->item(row,column)->setBackground(Qt::red); //ячейка окрашивается в желтый
    }
    ui->label_Avg->clear();
    ui->label_Avg->hide();
    ui->label_Min->clear();
    ui->label_Min->hide();
    ui->label_Max->clear();
    ui->label_Max->hide();
    ui->label_Sum->clear();
    ui->label_Sum->hide();
}


void MainWindow::on_pushButton_AddCol_clicked() //добавляем столбик
{
    ui->spinBox_Col->setValue(ui->spinBox_Col->value()+1);
    ui->label_Sum->clear();
    ui->label_Min->clear();
    ui->label_Max->clear();
    ui->label_Avg->clear();
}


void MainWindow::on_pushButton_DelCol_clicked() //удаляем столбик
{
    int col = ui->tableWidget->columnCount();
    if  (col>1)
    {
        ui->tableWidget->setColumnCount(col-1); //удаление в таблице
        ui->spinBox_Col->setValue(ui->spinBox_Col->value()-1); //удаление в спинбоксе
    }
    ui->label_Sum->clear();
    ui->label_Min->clear();
    ui->label_Max->clear();
    ui->label_Avg->clear();
}


void MainWindow::on_spinBox_Col_valueChanged(int arg1) //изменение в спинбоксе
{
    ui->tableWidget->setColumnCount(arg1);
    ui->label_Sum->clear();
    ui->label_Min->clear();
    ui->label_Max->clear();
    ui->label_Avg->clear();
}


void MainWindow::on_pushButton_Min_clicked() //поиск минимального значения
{
    no_auto_change=false;// ручной ввод
    int column = ui->tableWidget->columnCount(); //ссчитывание кол-ва столбцов
    int min = 0;//изначальное значение минимума
    bool isError = false; //присутствие/отсутствие ошибки
    bool flag_error = false;


    QTableWidgetItem *item = ui->tableWidget->item(0, 0);
    if(item == nullptr) //если ячейка пуста
    {
        item = new QTableWidgetItem();
        ui->tableWidget->setItem(0, 0, item); // установка пустого значения в ячейку
        ui->tableWidget->item(0,0)->setBackground(Qt::red); //окраска ячейки
        ui->label_Error->show(); //показываем лейбл ошибки
        ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
        ui->tableWidget->scrollToItem(item);

        //установка цвета лейбла ошибки
        QPalette pal = ui->label_Error->palette();
        pal.setColor(QPalette::WindowText, Qt::red);
        ui->label_Error->setPalette(pal);
        if (flag_error==false)
        {
            ui->tableWidget->selectColumn(0);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(0,0));
        }
        flag_error = true;
        //очищаем значения при ошибке
        ui->label_Sum->clear();
        ui->label_Min->clear();
        ui->label_Max->clear();
        ui->label_Avg->clear();
        isError = true;
    }

    //проверка значения
    bool flag = false;
    int val = item->text().toInt(&flag); //ссчитывание значения с ячейки
    if(!flag) //в ячейке не int
    {
        ui->tableWidget->item(0,0)->setBackground(Qt::red); //окраска ячейки
        ui->label_Error->show(); //показываем лейбл ошибки
        ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
        ui->tableWidget->scrollToItem(item);
        //окрашиваем лейбл ошибки
        QPalette pal = ui->label_Error->palette();
        pal.setColor(QPalette::WindowText, Qt::red);
        ui->label_Error->setPalette(pal);
        if (flag_error==false)
        {
            ui->tableWidget->selectColumn(0);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(0,0));
        }
        flag_error = true;


        //очищаем значения при ошибках
        ui->label_Sum->clear();
        ui->label_Min->clear();
        ui->label_Max->clear();
        ui->label_Avg->clear();

        isError = true;
    }
    else
    {

        min = val;
    }

    for (int j=1; j<column; j++) //проходим по ячейкам
    {
        QTableWidgetItem *item = ui->tableWidget->item(0,j);
        if(item == nullptr) // проверка на пустоту ячейки
        {
            // если элемент пустой выдаем ошибку
            item = new QTableWidgetItem();
            ui->tableWidget->setItem(0,j, item); // установка пустого значения в ячейку
            ui->tableWidget->item(0,j)->setBackground(Qt::red);
            ui->label_Error->show();
            ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
            QPalette pal = ui->label_Error->palette();
            pal.setColor(QPalette::WindowText, Qt::red);//устанавливаем цвет
            if (flag_error==false)
            {
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
            }
            flag_error = true;
            ui->label_Error->setPalette(pal); //устанавливаем цвет
            ui->label_Sum->clear();
            ui->label_Min->clear();
            ui->label_Max->clear();
            ui->label_Avg->clear();
            isError = true;
        }

        //проверка на значение
        bool flag = false;
        int val = item->text().toInt(&flag); //переводим значение в int
        if(!flag)
        {// если есть ошибки
            ui->tableWidget->item(0,j)->setBackground(Qt::red); //окрашиваем ячейки
            ui->label_Error->show(); //показываем лейбл ошибки
            ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
            if (flag_error==false)
            {
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
            }
            flag_error = true;

            //окраска ошибки
            QPalette pal = ui->label_Error->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_Error->setPalette(pal);
            //очищаем значения при ошибке
            ui->label_Sum->clear();
            ui->label_Min->clear();
            ui->label_Max->clear();
            ui->label_Avg->clear();

            isError = true;
        }

        if(val < min)// сравниваем значения
        {
            min = val;
        }
    }

    if(!isError) //вывод минимального значения
    {
        ui->label_Error->clear(); //очищаем лейбл ошибки
        ui->label_Min->show(); //показываем лейбл минимума
        ui->label_Min->setNum(min); //выводим минимум

    }
    no_auto_change=true; //не ручной ввод
}











void MainWindow::on_pushButton_Max_clicked() // поиск максимума
{
    no_auto_change=false;// не ручной вывод
    int column = ui->tableWidget->columnCount(); //получаем кол-во стобцов
    int max = 0;//изначальное значение максимума
    bool isError = false; //присутствие/отсутствие ошибки
    bool flag_error = false;

    QTableWidgetItem *item = ui->tableWidget->item(0, 0); //выделение памяти
    if(item == nullptr) //в ячейке пусто
    {
        // если элемент пустой выдаем ошибку
        item = new QTableWidgetItem();
        ui->tableWidget->setItem(0, 0, item); // установка пустого значения в ячейку
        ui->tableWidget->item(0,0)->setBackground(Qt::red); //красим ячейку
        ui->label_Error->show(); //показываем лейбл ошибки
        ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
        if (flag_error==false)
        {
            ui->tableWidget->selectColumn(0);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(0,0));
        }
        flag_error = true;
        //окрашиваем лейбл ошибки
        QPalette pal = ui->label_Error->palette();
        pal.setColor(QPalette::WindowText, Qt::red);
        ui->label_Error->setPalette(pal);

        //очищаем значения при ошибке
        ui->label_Sum->clear();
        ui->label_Min->clear();
        ui->label_Max->clear();
        ui->label_Avg->clear();

        isError = true;
    }

    //проверка значения
    bool flag = false;
    int val = item->text().toInt(&flag); //перевод значения в ячейке
    if(!flag)
    {// если есть ошибки
        ui->tableWidget->item(0,0)->setBackground(Qt::red); //окрашиваем ячейку
        ui->label_Error->show(); //показываем лейбл ошибки
        ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
        //окрашиваем лейбл ошибки
        QPalette pal = ui->label_Error->palette();
        pal.setColor(QPalette::WindowText, Qt::red);
        ui->label_Error->setPalette(pal);
        if (flag_error==false)
        {
            ui->tableWidget->selectColumn(0);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(0,0));
        }
        flag_error = true;
        //очищаем значения при ошибке
        ui->label_Sum->clear();
        ui->label_Min->clear();
        ui->label_Max->clear();
        ui->label_Avg->clear();

        isError = true;
    }
    else
    {

        max = val;
    }

    for (int j=1; j<column; j++) //проходим по ячейкам
    {
        QTableWidgetItem *item = ui->tableWidget->item(0,j); //выделение памяти
        if(item == nullptr) // проверка на пустоту ячейки
        {
            // если элемент пустой выдаем ошибку
            item = new QTableWidgetItem();
            ui->tableWidget->setItem(0,j, item); // установка пустого значения в ячейку
            ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячеек
            ui->label_Error->show(); //показываем лейбл ошибки
            ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
            //окрашиваем лейбл ошибки
            QPalette pal = ui->label_Error->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_Error->setPalette(pal);
            if (flag_error==false)
            {
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
            }
            flag_error = true;
            //очистка значений при ошибке
            ui->label_Sum->clear();
            ui->label_Min->clear();
            ui->label_Max->clear();
            ui->label_Avg->clear();
            isError = true;
        }

        //проверка на значение
        bool flag = false;
        int val = item->text().toInt(&flag); //перевод ячейки в int

        if(!flag) //в ячейке не int
        {
            ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячейки
            ui->label_Error->show(); //показываем лейбл ошибки
            ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
            if (flag_error==false)
            {
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
            }
            flag_error = true;

            //окрашиваем лейбл ошибки
            QPalette pal = ui->label_Error->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_Error->setPalette(pal);
            //очищаем значения при ошибке
            ui->label_Sum->clear();
            ui->label_Min->clear();
            ui->label_Max->clear();
            ui->label_Avg->clear();


            isError = true;
        }

        if(val > max)// сравниваем значения
        {
            max = val;
        }
    }
    if(!isError) //если нет ошибок

    {
        ui->label_Error->clear(); //очищаем лейбл ошибки
        ui->label_Max->show(); //показываем лейбл максимума
        ui->label_Max->setNum(max); //выводим значение максимума

    }
    no_auto_change=true;// не ручной ввод
}







void MainWindow::on_pushButton_Avg_clicked() //среднее арифметическое
{
    no_auto_change=false;//не ручной ввод
    int column = ui->tableWidget->columnCount();//получаем кол-во столбцов
    double avg = 0.0;//изначальное значение среднего
    double sum = 0.0;//изначальное значение суммы из ячеек
    bool isError = false;//отсутствие/присутствие ошибок
    bool flag_error = false;

    for (int j=0; j<column; j++ ) //проходим по значениям
    {
        QTableWidgetItem *item = ui->tableWidget->item(0,j);
        if (item == nullptr) //ячейка не существует
        {
            item = new QTableWidgetItem();
            ui->tableWidget->setItem(0,j, item);

            ui->tableWidget->item(0,j)->setBackground(Qt::red); //окрашиваем ячейки
            ui->label_Error->show(); //показываем лейбл ошибки
            ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке    
            //окрашиваем лейбл ошибки
            QPalette pal = ui->label_Error->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_Error->setPalette(pal);
            if (flag_error==false)
            {
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
            }
            flag_error = true;
            //очищаем значения при ошибке
            ui->label_Sum->clear();
            ui->label_Min->clear();
            ui->label_Max->clear();
            ui->label_Avg->clear();

            isError = true;
        }
        bool flag = false;

        int val = item->text().toInt(&flag); //перевод значения ячейки в int
        if (!flag) // в ячейке не int
        {
            ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячейки
            ui->label_Error->show(); //показываем лейбл ошибки
            ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
            if (flag_error==false)
            {
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
            }
            flag_error = true;

            //окрашиваем лейбл ошибки
            QPalette pal = ui->label_Error->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_Error->setPalette(pal);
            //очищаем значения при ошибке
            ui->label_Sum->clear();
            ui->label_Min->clear();
            ui->label_Max->clear();
            ui->label_Avg->clear();
            isError = true;//ошибка присутствует
        }
        sum += val; //рассчет суммы
    }
    if(!isError)//нет ошибок
    {
        avg = sum/column;//вычисление среднего значения
        ui->label_Error->clear(); //очищение лейбла ошибки
        ui->label_Avg->show(); //показываем лейбл среднего
        ui->label_Avg->setNum(avg); //выводим среднее значение


    }
    no_auto_change=true;// не ручной ввод
}




void MainWindow::on_pushButton_Bubble_clicked() //пузырьковая сортировка
{
    no_auto_change=false;//не ручной ввод
    int column = ui->tableWidget->columnCount();//получаем кол-во столбцов
    bool isError = false;//отсутствие/присутствие ошибок
    int temp = 0; //временная переменная
    bool flag_error = false;


        for (int j=0; j<column; j++ ) //проходим по значениям
        {
            QTableWidgetItem *item = ui->tableWidget->item(0,j);
            if (item == nullptr) //ячейка не существует
            {
                item = new QTableWidgetItem();
                ui->tableWidget->setItem(0,j, item);

                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окрашиваем ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;
                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();

                isError = true;
            }
            bool flag = false;

            mas_table[j]=ui->tableWidget->item(0,j)->text().toInt(&flag);//перевод значения ячейки в int
            if (!flag) // в ячейке не int
            {
                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;

                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
//                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();
                isError = true;//ошибка присутствует
            }

        }
        if(!isError)//нет ошибок
        {
            for (int j=0;j<column-1;j++) //собственно алгоритм
                for (int j=0;j<column-1;j++)
                    if (mas_table[j]>mas_table[j+1])
                    {
                        temp=mas_table[j];
                        mas_table[j]=mas_table[j+1];
                        mas_table[j+1]=temp;
                        ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j])); //записываем значения в ячейки
                        ui->tableWidget->item(0,j+1)->setText(QString::number(mas_table[j+1]));

                    }
            ui->label_Error->clear(); //очищаем и скрываем лейбл ошибки
            ui->label_Error->hide();


        }
        no_auto_change=true;// не ручной ввод

}

void quick_sort(int mass[],int first,int last)//рекурсивный алгоритм быстрой сортировки
{
    int pivot;
    int j;
    int temp;
    int i;

         if(first<last)
         {
             pivot=first;
             i=first;
             j=last;

             while(i<j)
             {
                 while(mass[i]<=mass[pivot]&&i<last)
                     i++;
                 while(mass[j]>mass[pivot])
                     j--;
                 if(i<j)
                 {
                     temp=mass[i];
                      mass[i]=mass[j];
                      mass[j]=temp;
                 }
             }

             temp=mass[pivot];
             mass[pivot]=mass[j];
             mass[j]=temp;
             quick_sort(mass,first,j-1);
             quick_sort(mass,j+1,last);

        }
}

void MainWindow::on_pushButton_Quick_clicked() //быстрая сортировка
{
    no_auto_change=false;//не ручной ввод
    int column = ui->tableWidget->columnCount();//получаем кол-во столбцов
    bool isError = false;//отсутствие/присутствие ошибок
    bool flag_error=false;



        for (int j=0; j<column; j++ ) //проходим по значениям
        {
            QTableWidgetItem *item = ui->tableWidget->item(0,j);
            if (item == nullptr) //ячейка не существует
            {
                item = new QTableWidgetItem();
                ui->tableWidget->setItem(0,j, item);

                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окрашиваем ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;
                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();

                isError = true;
            }
            bool flag = false;

            mas_table[j]=ui->tableWidget->item(0,j)->text().toInt(&flag);//перевод значения ячейки в int
            if (!flag) // в ячейке не int
            {
                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;

                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);

//                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();
                isError = true;//ошибка присутствует
            }

        }
        if(!isError)//нет ошибок
        {
            quick_sort(mas_table,0, column-1); //используем написанную функцию
            for (int j = 0;j<column;j++)
            {
                ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j])); //записываем значения в ячейки

            }
            ui->label_Error->clear();
            ui->label_Error->hide();
        }
        no_auto_change=true;// не ручной ввод

}



void MainWindow::on_pushButton_Monkey_clicked() //обезьянья сортировка
{
    no_auto_change=false;//не ручной ввод
    int column = ui->tableWidget->columnCount();//получаем кол-во столбцов
    bool isError = false;//отсутствие/присутствие ошибок
    int temp = 0; //временная переменная
    bool sorted = false;
    bool flag_error = false;

        for (int j=0; j<column; j++ ) //проходим по значениям
        {
            QTableWidgetItem *item = ui->tableWidget->item(0,j);
            if (item == nullptr) //ячейка не существует
            {
                item = new QTableWidgetItem();
                ui->tableWidget->setItem(0,j, item);

                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окрашиваем ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;
                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();

                isError = true;
            }
            bool flag = false;

            mas_table[j]=ui->tableWidget->item(0,j)->text().toInt(&flag);//перевод значения ячейки в int
            if (!flag) // в ячейке не int
            {
                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;

                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);

//                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();
                isError = true;//ошибка присутствует
            }

        }
        if(!isError)//нет ошибок
        {
            if (column<=10) //будем использовать не более 10 значений, т.к. обезьянья сортировка очень неэффективная
            {
                while(!sorted)
                {
                    int i=rand()%column;
                    int j=rand()%column;
                    temp=mas_table[i];
                    mas_table[i]=mas_table[j];
                    mas_table[j]=temp;
                    ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
                    ui->tableWidget->item(0,i)->setText(QString::number(mas_table[i]));
                    sorted=true;
                    for (int l=0;l<column-1;l++)
                    {
                        if (mas_table[l]>mas_table[l+1])
                        {
                            sorted=false;
                        }
                    }
                }
                ui->label_Error->clear(); //очищаем и скрываем лейбл ошибки
                ui->label_Error->hide();
            }
            else
            {
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Слишком много ячеек, \n рекомендуемое кол-во: 10");// вывод сообщения об ошибке
                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);

                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();
            }


        }
        no_auto_change=true;// не ручной ввод

}


void MainWindow::on_pushButton_Gnome_clicked() //гномья сортировка
{
    no_auto_change=false;//не ручной ввод
    int column = ui->tableWidget->columnCount();//получаем кол-во столбцов
    bool isError = false;//отсутствие/присутствие ошибок
    int temp = 0;
    bool flag_error = false;


        for (int j=0; j<column; j++ ) //проходим по значениям
        {
            QTableWidgetItem *item = ui->tableWidget->item(0,j);
            if (item == nullptr) //ячейка не существует
            {
                item = new QTableWidgetItem();
                ui->tableWidget->setItem(0,j, item);

                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окрашиваем ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;
                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();

                isError = true;
            }
            bool flag = false;
            mas_table[j]=ui->tableWidget->item(0,j)->text().toInt(&flag);//перевод значения ячейки в int
            if (!flag) // в ячейке не int
            {
                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;

                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
//                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();
                isError = true;//ошибка присутствует
            }

        }
        if(!isError)//нет ошибок
        {
            int j=1;
            int k = 2; //переменная чтобы избежать Segmentation Fault
            while (j<column)
            {
                if (mas_table[j-1]<=mas_table[j])
                {
                    j=k;
                    k+=1;
                }
                else
                {
                    temp=mas_table[j];
                    mas_table[j]=mas_table[j-1];
                    mas_table[j-1]=temp;
                    ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
                    ui->tableWidget->item(0,j-1)->setText(QString::number(mas_table[j-1]));
                    j--;
                    if (j==0)
                    {
                        j=k;
                        k+=1;

                    }
                }
            }
            ui->label_Error->clear();
            ui->label_Error->hide();


        }
        no_auto_change=true;// не ручной ввод
}



void MainWindow::on_pushButton_Hairbrush_clicked()
{
    no_auto_change=false;//не ручной ввод
    int column = ui->tableWidget->columnCount();//получаем кол-во столбцов
    bool isError = false;//отсутствие/присутствие ошибок
    int temp = 0;
    int n = column;
    double s=1.247;
    bool flag_error = false;

        for (int j=0; j<column; j++ ) //проходим по значениям
        {
            QTableWidgetItem *item = ui->tableWidget->item(0,j);
            if (item == nullptr) //ячейка не существует
            {
                item = new QTableWidgetItem();
                ui->tableWidget->setItem(0,j, item);

                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окрашиваем ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;
                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();

                isError = true;
            }
            bool flag = false;

            mas_table[j]=ui->tableWidget->item(0,j)->text().toInt(&flag);//перевод значения ячейки в int
            if (!flag) // в ячейке не int
            {
                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;

                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
//                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();
                isError = true;//ошибка присутствует
            }

        }
        if(!isError)//нет ошибок
        {
            for (int j=0;j<column;j++) //собственно алгоритм
            {
                n/=s;
                for (int j=0;j<column-n;j++)
                {
                    if (mas_table[j]>mas_table[j+n])
                    {
                        temp=mas_table[j];
                        mas_table[j]=mas_table[j+n];
                        mas_table[j+n]=temp;
                        ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
                        ui->tableWidget->item(0,j+n)->setText(QString::number(mas_table[j+n]));
                    }
                }
            }
            ui->label_Error->clear(); //очищаем и скрываем лейбл ошибки
            ui->label_Error->hide();


        }
        no_auto_change=true;// не ручной ввод

}


void MainWindow::on_pushButton_Shaker_clicked() //шейкерная сортировка
{
    no_auto_change=false;//не ручной ввод
    int column = ui->tableWidget->columnCount();//получаем кол-во столбцов
    bool isError = false;//отсутствие/присутствие ошибок
    //int temp = 0;
    int left, right;
    left = 1;
    right = column-1;
    bool flag_error = false;


        for (int j=0; j<column; j++ ) //проходим по значениям
        {
            QTableWidgetItem *item = ui->tableWidget->item(0,j);
            if (item == nullptr) //ячейка не существует
            {
                item = new QTableWidgetItem();
                ui->tableWidget->setItem(0,j, item);

                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окрашиваем ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;

                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();

                isError = true;
            }
            bool flag = false;

            mas_table[j]=ui->tableWidget->item(0,j)->text().toInt(&flag);//перевод значения ячейки в int
            if (!flag) // в ячейке не int
            {
                ui->tableWidget->item(0,j)->setBackground(Qt::red); //окраска ячейки
                ui->label_Error->show(); //показываем лейбл ошибки
                ui->label_Error->setText("Ошибка в ячейке");// вывод сообщения об ошибке
                if (flag_error==false)
                {
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0,j));
                }
                flag_error = true;


                //окрашиваем лейбл ошибки
                QPalette pal = ui->label_Error->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_Error->setPalette(pal);
                //очищаем значения при ошибке
                ui->label_Sum->clear();
                ui->label_Min->clear();
                ui->label_Max->clear();
                ui->label_Avg->clear();
                isError = true;//ошибка присутствует

            }

        }
        if(!isError)//нет ошибок
        {
            while (left <= right)
            {
                for (int j = right; j >= left; j--)
                {
                    if (mas_table[j-1] > mas_table[j])
                    {
                        swap(mas_table[j-1], mas_table[j]);
                        ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
                        ui->tableWidget->item(0,j-1)->setText(QString::number(mas_table[j-1]));
                    }
                }
                left++;
                for (int j = left; j <= right; j++)
                {
                    if (mas_table[j-1] > mas_table[j])
                    {
                        swap(mas_table[j-1], mas_table[j]);
                        ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
                        ui->tableWidget->item(0,j-1)->setText(QString::number(mas_table[j-1]));
                    }
                }
                right--;

            }
            ui->label_Error->clear();
            ui->label_Error->hide();


        }
        no_auto_change=true;// не ручной ввод
}

