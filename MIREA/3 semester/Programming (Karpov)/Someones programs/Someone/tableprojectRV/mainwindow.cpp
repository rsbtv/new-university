#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : //конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    no_auto_change=true;
    ui->spinBox_row->setMaximum(MAX_MAS_SIZE);

    on_spinBox_row_valueChanged(2);

    size=ui->tableWidget->rowCount();
    mas_table=new int [size];
}

MainWindow::~MainWindow() //деструктор
{
    delete ui;
}

void MainWindow::on_pushButton_addrow_clicked()//добавляем строку
{
    ui->spinBox_row->setValue(ui->spinBox_row->value()+1);
}

void MainWindow::on_pushButton_delrow_clicked()//удаляем строку
{
    ui->spinBox_row->setValue(ui->spinBox_row->value()-1);
    ui->label_SearchCountValue->clear();
    ui->textEdit->clear();
    //    for (int i=0;i<size;i++)
    //    {
    //        ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
    //    }
    clearMinAveMaxValues();
}

void MainWindow::on_spinBox_row_valueChanged(int arg1)//изменено значение строки
{
    ui->tableWidget->setRowCount(arg1);
    size=arg1;//запомнили новый размер массива
    ui->label_SearchCountValue->clear();
    ui->textEdit->clear();
    clearMinAveMaxValues();

    if (mas_table != nullptr)
        delete [] mas_table;
    mas_table=new int [size];
}

void MainWindow::on_pushButton_sum_clicked()//вычисляем сумму
{
    no_auto_change=false;
    int row=ui->tableWidget->rowCount();
    int sum=0;
    bool flag;
    bool isError=false;//вывод значения при отсутствии ошибок

    for (int i=0; i<row; i++)//работа с массивом
        if (ui->tableWidget->item(i,0)!=nullptr)//проверка существования ячейки
        {//существует
            sum+=ui->tableWidget->item(i,0)->text().toInt(&flag);//вычисляем сумму
            if (!flag)
            {
                ui->label_sum->setText("Ошибка");
                if (!isError)
                {
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
                }
                QPalette pal=ui->label_sum->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_sum->setPalette(pal);

                isError=true;
            }
        }
        else
        {//не существует
            //создаём
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);

            //ошибка при пустой ячейке
            ui->label_sum->setText("Ошибка");
            if (!isError)
            {
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
            QPalette pal=ui->label_sum->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_sum->setPalette(pal);

            isError=true;
        }

    //вывод значения при отсутствии ошибок
    if (!isError)
    {
        ui->label_sum->setNum(sum);
        QPalette pal=ui->label_sum->palette();
        pal.setColor(QPalette::WindowText, Qt::black);
        ui->label_sum->setPalette(pal);
    }

    no_auto_change=true;
}

void MainWindow::on_pushButton_random_clicked()//заполнение таблицы рандомными значениями
{
    no_auto_change=false;
    int row=ui->tableWidget->rowCount();
    int val;

    for (int i=0; i<row; i++)//работа с массивом
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {//расширение памяти для задачи значения в ячейке
            QTableWidgetItem * ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
        }
        ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
        val=rand()%201-100;//заполнение ячейки рандомными значениями от -100 до 100
        ui->tableWidget->item(i,0)->setText(QString::number(val));
    }

    //авто вычисление всех значений при рандомном вводе
    on_pushButton_sum_clicked();
    on_pushButton_max_clicked();
    on_pushButton_min_clicked();
    on_pushButton_ave_clicked();
    ui->label_SearchCountValue->clear();
    ui->textEdit->clear();
    no_auto_change=true;
}

void MainWindow::on_pushButton_max_clicked()//вычисление максимума
{
    no_auto_change=false;
    int row=ui->tableWidget->rowCount();
    int max=0;
    bool flag=false;
    bool isError=false;//вывод значения при отсутствии всех ошибок

    QTableWidgetItem *item=ui->tableWidget->item(0,0);
    if (item==nullptr)
    {//если ячейка не существует
        //создаём
        QTableWidgetItem * ti;//добавление памяти
        ti=new QTableWidgetItem;
        ui->tableWidget->setItem(0,0,ti);
        ui->tableWidget->item(0,0)->setBackgroundColor(Qt::red);

        //ошибка при пустой ячейке
        ui->label_max->setText("Ошибка");
        if (!isError)
        {
            ui->tableWidget->scrollToItem(item);
        }
        QPalette pal=ui->label_max->palette();
        pal.setColor(QPalette::WindowText, Qt::red);
        ui->label_max->setPalette(pal);

        isError=true;
    }
    else
    {
        int val=item->text().toInt(&flag);
        if (!flag)
        {
            ui->label_max->setText("Ошибка");
            if (!isError)
            {
                ui->tableWidget->scrollToItem(item);
            }
            QPalette pal=ui->label_max->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_max->setPalette(pal);

            isError=true;
        }
        else
        {
            max=val;
        }
    }

    for (int i=1; i<row; i++)//работа с массивом
        if (ui->tableWidget->item(i,0)!=nullptr)//проверка существования ячейки
        {//существует
            if ((ui->tableWidget->item(i,0)->text().toInt(&flag))>max)
                max=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (!flag)
            {
                ui->label_max->setText("Ошибка");
                if (!isError)
                {
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
                }
                QPalette pal=ui->label_max->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_max->setPalette(pal);

                isError=true;
            }
        }
        else
        {//не существует
            //создаём
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);

            //ошибка при пустой ячейке
            ui->label_max->setText("Ошибка");
            if (!isError)
            {
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
            QPalette pal=ui->label_max->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_max->setPalette(pal);

            isError=true;
        }
    //вывод значения при отсутствии ошибок
    if (!isError)
    {
        ui->label_max->setNum(max);
        QPalette pal=ui->label_max->palette();
        pal.setColor(QPalette::WindowText, Qt::black);
        ui->label_max->setPalette(pal);
    }
    no_auto_change=true;
}

void MainWindow::on_pushButton_min_clicked()//вычисление минимума
{
    no_auto_change=false;
    int row=ui->tableWidget->rowCount();
    int min=0;
    bool flag=false;
    bool isError=false;//вывод значения при отсутствии всех ошибок

    QTableWidgetItem *item=ui->tableWidget->item(0,0);
    if (item==nullptr)
    {
        //создаём
        QTableWidgetItem * ti;//добавление памяти
        ti=new QTableWidgetItem;
        ui->tableWidget->setItem(0,0,ti);
        ui->tableWidget->item(0,0)->setBackgroundColor(Qt::red);

        //ошибка при пустой ячейке
        ui->label_min->setText("Ошибка");
        if (!isError)
        {
            ui->tableWidget->scrollToItem(item);
        }
        QPalette pal=ui->label_min->palette();
        pal.setColor(QPalette::WindowText, Qt::red);
        ui->label_min->setPalette(pal);

        isError=true;
    }
    else
    {
        int val=item->text().toInt(&flag);
        if (!flag)
        {
            ui->label_min->setText("Ошибка");
            if (!isError)
            {
                ui->tableWidget->scrollToItem(item);
            }
            QPalette pal=ui->label_min->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_min->setPalette(pal);

            isError=true;
        }
        else
        {
            min=val;
        }
    }

    for (int i=1; i<row; i++)//работа с массивом
        if (ui->tableWidget->item(i,0)!=nullptr)//проверка существования ячейки
        {//существует
            if ((ui->tableWidget->item(i,0)->text().toInt(&flag))<min)
                min=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (!flag)
            {
                ui->label_min->setText("Ошибка");
                if (!isError)
                {
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
                }
                QPalette pal=ui->label_min->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_min->setPalette(pal);

                isError=true;
            }
        }
        else
        {//не существует
            //создаём
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);

            //ошибка при пустой ячейке
            ui->label_min->setText("Ошибка");
            if (!isError)
            {
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
            QPalette pal=ui->label_min->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_min->setPalette(pal);

            isError=true;
        }
    //вывод значения при отсутствии ошибок
    if (!isError)
    {
        ui->label_min->setNum(min);
        QPalette pal=ui->label_min->palette();
        pal.setColor(QPalette::WindowText, Qt::black);
        ui->label_min->setPalette(pal);
    }
    no_auto_change=true;
}

void MainWindow::on_pushButton_ave_clicked()//вычисление среднего значения
{
    no_auto_change=false;
    int row=ui->tableWidget->rowCount();
    double sum=0;
    double average=0;
    int k=0;
    bool flag;
    bool isError=false;//вывод значения при отсутствии всех ошибок


    for (int i=0; i<row; i++)//работа с массивом
        if (ui->tableWidget->item(i,0)!=nullptr)//проверка существования ячейки
        {//существует
            sum+=ui->tableWidget->item(i,0)->text().toInt(&flag);//вычисляем сумму
            k++;//вычисляем количество ячеек
            if (!flag)
            {
                ui->label_ave->setText("Ошибка");
                if (!isError)
                {
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
                }
                QPalette pal=ui->label_ave->palette();
                pal.setColor(QPalette::WindowText, Qt::red);
                ui->label_ave->setPalette(pal);

                isError=true;
            }
        }
        else
        {//не существует
            //создаём
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);

            //ошибка при пустой ячейке
            ui->label_ave->setText("Ошибка");
            if (!isError)
            {
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
            QPalette pal=ui->label_ave->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_ave->setPalette(pal);

            isError=true;
        }

    average=sum/k;//вычисление среднего значения

    //вывод значения при отсутствии ошибок
    if (!isError)
    {
        ui->label_ave->setNum(average);
        QPalette pal=ui->label_ave->palette();
        pal.setColor(QPalette::WindowText, Qt::black);
        ui->label_ave->setPalette(pal);
    }
    no_auto_change=true;
}

void MainWindow::clearMinAveMaxValues()//функция для очистки минимума, максимума, среднего значения и суммы
{
    ui->label_min->setText("Минимум");
    ui->label_max->setText("Максимум");
    ui->label_ave->setText("Среднее значение");
    ui->label_sum->setText("Сумма");

    //возвращение чёрного цвета текстовым полям

    QPalette pal_min=ui->label_min->palette();
    pal_min.setColor(QPalette::WindowText, Qt::black);
    ui->label_min->setPalette(pal_min);

    QPalette pal_max=ui->label_max->palette();
    pal_max.setColor(QPalette::WindowText, Qt::black);
    ui->label_max->setPalette(pal_max);

    QPalette pal_ave=ui->label_ave->palette();
    pal_ave.setColor(QPalette::WindowText, Qt::black);
    ui->label_ave->setPalette(pal_ave);

    QPalette pal_sum=ui->label_sum->palette();
    pal_sum.setColor(QPalette::WindowText, Qt::black);
    ui->label_sum->setPalette(pal_sum);
}

void MainWindow::on_tableWidget_itemChanged(QTableWidgetItem *item)//запуск функции при смене значений ячеек
{
    if (no_auto_change)
    {
        clearMinAveMaxValues();//очистка функций
        ui->label_SearchCountValue->clear();
        ui->textEdit->clear();

        bool flag=false;
        item->text().toInt(&flag);
        if(!flag)//окрашиваем в красный ячейку при присутствии ошибки
        {
            no_auto_change=false;
            item->setBackground(QBrush(Qt::red));
            no_auto_change=true;
        }
        else
        {
            no_auto_change=false;
            item->setBackground(QBrush(Qt::white));//в белый при отсутствии
            no_auto_change=true;
            int row=item->row();//определяем на какой строке находится элемент
            mas_table[row]=item->text().toInt();//записываем значение в массив
        }
    }
}

void MainWindow::on_pushButton_bubble_clicked()//сортировка пузырьком
{
    no_auto_change=false;
    bool flag;//признак успешного преобразования ячейки
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    int *mas_table=new int [size];
    //формирование массива
    for (int i=0;i<size;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        for (int i=1;i<size;i++)
        {
            for (int j=0;j<size-i;j++)
            {
                if (mas_table[j]>mas_table[j+1])
                {
                    //Меняем местами
                    int t=mas_table[j];
                    mas_table[j]=mas_table[j+1];
                    mas_table[j+1]=t;
                }
            }
        }

        no_auto_change=true;//перед выводом отсортированного массива производим блокировку проверки и сброса мин, макс и среднего значения

        //вывод результата
        for (int i=0;i<size;i++)
            ui->tableWidget->item(i,0)->setText(QString::number(mas_table[i]));
        //проверки нет, так как она уже проведена и gl_flag равен true

        no_auto_change=false;//после вывода отсортированного массива разблокируем проверку и сброс мин, макс и среднего значения
        ui->label_SearchCountValue->clear();
        ui->textEdit->clear();
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }
    delete [] mas_table;
    mas_table=nullptr;
    no_auto_change=true;
}

void MainWindow::on_pushButton_gnom_clicked()//гномья сортировка
{
    no_auto_change=false;
    bool flag;//признак успешного преобразования ячейки
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    int *mas_table=new int [size];
    //формирование массива
    for (int i=0;i<size;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        int i=1;

        while (i<size)
        {
            if (i==0)
            {
                i=1;
            }

            if (mas_table[i-1]<=mas_table[i])
            {
                ++i;//идём вперед
            }
            else
            {
                //Меняем местами
                int t=mas_table[i];
                mas_table[i]=mas_table[i-1];
                mas_table[i-1]=t;
                --i;//идем назад
            }
        }

        no_auto_change=false;//перед выводом отсортированного массива производим блокировку проверки и сброса мин, макс и среднего значения

        //вывод результата
        for (int i=0;i<size;i++)
            ui->tableWidget->item(i,0)->setText(QString::number(mas_table[i]));
        //проверки нет, так как она уже проведена и gl_flag равен true

        no_auto_change=true;//после вывода отсортированного массива разблокируем проверку и сброс мин, макс и среднего значения
        ui->label_SearchCountValue->clear();
        ui->textEdit->clear();
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }
    delete [] mas_table;
    mas_table=nullptr;
    no_auto_change=true;
}

void MainWindow::QuickSortRec(int *mas, int size)//алгоритм реализации быстрой сортировки
{
    int i=0;//левая граница массива
    int j=size-1;//правая граница массива

    //Центральный элемент массива
    int mid=mas[size/2];

    //Делим массив
    do
    {
        //Пробегаем элементы, ищем те, которые нужно перекинуть в другую часть
        //В левой части массива пропускаем(оставляем на месте) элементы, которые меньше центрального
        while(mas[i]<mid)
        {
            i++;
        }
        //В правой части пропускаем элементы, которые больше центрального
        while(mas[j]>mid)
        {
            j--;
        }

        //Меняем местами
        if (i<=j)
        {
            int t=mas[i];
            mas[i]=mas[j];
            mas[j]=t;

            i++;
            j--;
        }
    } while (i<=j);


    //Рекурсивные вызовы, если осталось, что сортировать
    if(j>0)
    {
        //"Левый кусок"
        QuickSortRec(mas, j+1);
    }
    if (i<size)
    {
        //"Правый кусок"
        QuickSortRec(&mas[i], size-i);
    }
}

void MainWindow::on_pushButton_quick_clicked()//быстрая сортировка
{
    no_auto_change=false;
    bool flag;//признак успешного преобразования ячейки
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    int *mas_table=new int [size];
    //формирование массива
    for (int i=0;i<size;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        QuickSortRec(mas_table,size);

        no_auto_change=false;//перед выводом отсортированного массива производим блокировку проверки и сброса мин, макс и среднего значения

        //вывод результата
        for (int i=0;i<size;i++)
            ui->tableWidget->item(i,0)->setText(QString::number(mas_table[i]));
        //проверки нет, так как она уже проведена и gl_flag равен true

        no_auto_change=true;//после вывода отсортированного массива разблокируем проверку и сброс мин, макс и среднего значения
        ui->label_SearchCountValue->clear();
        ui->textEdit->clear();
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }
    delete [] mas_table;
    mas_table=nullptr;
    no_auto_change=true;
}

void MainWindow::on_pushButton_brush_clicked()//сортировка расческой
{
    no_auto_change=false;
    bool flag;//признак успешного преобразования ячейки
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    int *mas_table=new int [size];
    //формирование массива
    for (int i=0;i<size;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        double factor=1.2473309; // фактор уменьшения
        int step=size-1; // шаг сортировки

        //Последняя итерация цикла, когда step==1 эквивалентна одному проходу сортировки пузырьком
        while (step>=1)
        {
            for (int i=0;i+step<size;i++)
            {
                if (mas_table[i]>mas_table[i+step])
                {
                    //Меняем местами
                    int t=mas_table[i];
                    mas_table[i]=mas_table[i+step];
                    mas_table[i+step]=t;
                }
            }
            step/=factor;
        }

        no_auto_change=false;//перед выводом отсортированного массива производим блокировку проверки и сброса мин, макс и среднего значения

        //вывод результата
        for (int i=0;i<size;i++)
            ui->tableWidget->item(i,0)->setText(QString::number(mas_table[i]));
        //проверки нет, так как она уже проведена и gl_flag равен true

        no_auto_change=true;//после вывода отсортированного массива разблокируем проверку и сброс мин, макс и среднего значения
        ui->label_SearchCountValue->clear();
        ui->textEdit->clear();
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }
    delete [] mas_table;
    mas_table=nullptr;
    no_auto_change=true;
}

void MainWindow::on_pushButton_monkey_clicked()//обезьянья сортировка
{
    no_auto_change=false;
    bool flag;//признак успешного преобразования ячейки
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    //    int *mas_table=new int [size];
    //формирование массива
    for (int i=0;i<size;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        if (size>5)
        {
            QMessageBox::information(this,"Ошибка","Обезьянью сортировку лучше не использовать для массива, состоящего из более пяти элементов.",QMessageBox::Ok);
        }
        else
        {
            int count=0;
            while (!isSortmasCorrect())//выполняем, пока массив не отсортируется
            {
                shuffle();
                count++;
                if (count==10000)
                {
                    break;
                }
            }
            if (!isSortmasCorrect())
            {
                QMessageBox::information(this,"Ошибка","Не удалось отсортировать массив. Попробуйте еще раз.",QMessageBox::Ok);
            }
        }

        no_auto_change=false;//перед выводом отсортированного массива производим блокировку проверки и сброса мин, макс и среднего значения

        //вывод результата
        for (int i=0;i<size;i++)
            ui->tableWidget->item(i,0)->setText(QString::number(mas_table[i]));
        //проверки нет, так как она уже проведена и gl_flag равен true

        no_auto_change=true;//после вывода отсортированного массива разблокируем проверку и сброс мин, макс и среднего значения
        ui->label_SearchCountValue->clear();
        ui->textEdit->clear();
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }
    //    delete [] mas_table;
    //    mas_table=nullptr;
    no_auto_change=true;
}

bool MainWindow::isSortmasCorrect()//проверяем, отсортирован массив или нет(обезьянья сортировка)
{
    for (int i=1;i<size;i++)
    {
        if (mas_table[i-1]>mas_table[i])
        {
            return false;
        }
    }
    return true;
}

void MainWindow::shuffle()//рандомно переставляем элементы(обезьянья сортировка)
{
    for (int i=0;i<size;i++)
    {
        int random_index=rand()%size;
        int t=mas_table[i];
        mas_table[i]=mas_table[random_index];
        mas_table[random_index]=t;
    }
}

void MainWindow::on_pushButton_delduplicates_clicked()//удаление дубликатов
{
    no_auto_change=false;
    int row=ui->tableWidget->rowCount();
    //int mas_NoRepeats[200];//создаем массив, состоящий без повторяющихся элементов
    int NoRepeatsCount=0;//количество неповторяющихся элементов
    bool flag;//признак успешного преобразования ячейки
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    int *mas_NoRepeats=new int [size];
    int *mas_table=new int [size];

    //формирование массива
    for (int i=0;i<row;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                //ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        bool sorted=isSortmasCorrect();
        if (sorted)
        {//удаление в отсортированном массиве
            int SomeItem=mas_table[0];
            mas_NoRepeats[0]=mas_table[0];
            NoRepeatsCount++;
            for (int i=1;i<size;i++)
            {
                if (mas_table[i]!=SomeItem)
                {
                    mas_NoRepeats[NoRepeatsCount]=mas_table[i];
                    SomeItem=mas_table[i];
                    NoRepeatsCount++;
                }
            }
            if (NoRepeatsCount!=size)
            {
                ui->label_SearchCountValue->clear();
                ui->textEdit->clear();
                for (int i=0;i<NoRepeatsCount;i++)
                {
                    ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
                }
            }

        }
        else
        {//удаление в неотсортированном массиве
            for (int i=0;i<size;i++)
            {
                bool exist=false;
                for (int j=0;j<i;j++)
                {
                    if (mas_table[j]==mas_table[i])
                    {
                        exist=true;
                    }
                }
                if (!exist)
                {
                    mas_NoRepeats[NoRepeatsCount]=mas_table[i];
                    NoRepeatsCount++;
                }
                else
                {
                    ui->label_SearchCountValue->clear();
                    ui->textEdit->clear();
                    for (int i=0;i<NoRepeatsCount;i++)
                    {
                        ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
                    }
                }
            }

        }

        size=NoRepeatsCount;
        for (int i=0;i<size;i++)
        {
            mas_table[i]=mas_NoRepeats[i];
        }

        ui->spinBox_row->setValue(NoRepeatsCount);

        //вывод результата
        for (int i=0;i<size;i++)
            ui->tableWidget->item(i,0)->setText(QString::number(mas_table[i]));
        //проверки нет, так как она уже проведена и gl_flag равен true
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }

    delete [] mas_NoRepeats;
    mas_NoRepeats=nullptr;
    delete [] mas_table;
    mas_table=nullptr;

    clearMinAveMaxValues();
    no_auto_change=true;
}

void MainWindow::on_pushButton_const_clicked()//заполнение массива одинаковыми элементами
{
    no_auto_change=false;
    int row=ui->tableWidget->rowCount();
    int val=ui->lineEdit_const->text().toInt();

    for (int i=0; i<row; i++)//работа с массивом
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {//расширение памяти для задачи значения в ячейке
            QTableWidgetItem * ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
        }
        ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
        ui->tableWidget->item(i,0)->setText(QString::number(val));
    }

    ui->label_SearchCountValue->clear();
    ui->textEdit->clear();
    clearMinAveMaxValues();
    no_auto_change=true;
}

void MainWindow::on_pushButton_search_clicked()//поиск элементов
{
    no_auto_change=false;
    bool flag;
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    int *mas_table=new int [size];
    //формирование массива
    for (int i=0;i<size;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        bool flag=false;
        int SearchValue=ui->lineEdit_SearchValue->text().toInt(&flag);
        if (!flag)
        {
            for (int i=0;i<size;i++)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            ui->label_SearchCountValue->setText("Введено некорректное значение");
            //ui->lineEdit_SearchItemsNumbers->clear();
            ui->textEdit->clear();
            QPalette pal=ui->label_SearchCountValue->palette();
            pal.setColor(QPalette::WindowText, Qt::red);
            ui->label_SearchCountValue->setPalette(pal);
            return;
        }

        bool isSorted=isSortmasCorrect();
        int SearchCount=0;//переменная, которая хранит количество найденных ячеек
        QString SearchedItemsNumbers="";//переменная, которая хранит номера найденных ячеек


        if(!isSorted)
        {//если массив не отсортирован
            for (int i=0;i<size;i++)
            {
                if(mas_table[i]==SearchValue)
                {
                    SearchCount++;
                    ui->tableWidget->item(i,0)->setBackgroundColor(Qt::green);


                    if (SearchedItemsNumbers!="")
                    {
                        SearchedItemsNumbers.append(", ");
                    }
                    SearchedItemsNumbers.append(QString::number(i+1));
                }
            }
        }
        else
        {//массив отсортирован, воспользуемся бинарным поиском
            int mid=size/2;//находим центральный элемент
            int left=0;//крайний элемент слева
            int right=size-1;//крайний элемент справа

            int lastleft=-1;//ставим значение -1, чтобы не было проблем при первом запуске цикла
            int lastright=-1;//ставим значение -1, чтобы не было проблем при первом запуске цикла

            while(mas_table[mid]!=SearchValue) //&& (mas_table[mid+1]!=SearchValue))
            {//проверка на бесконечный цикл
                if((left==lastleft) && (right==lastright))
                {//граница не изменилась
                    break;//выходим из цикла, так как значение не было найдено
                }

                //сохраняем последние значения границ
                lastleft=left;
                lastright=right;

                //сдвигаем границы
                if(SearchValue<mas_table[mid])//если искомое число меньше выбранного центра
                {
                    right=mid;//сдвигаем правую границу влево
                }
                else //если искомое число больше выбранного центра
                {
                    left=mid;//сдвигаем левую границу вправо
                }
                mid=(left+right)/2;//рассчитываем новую центральную границу
            }

            //цикл закончился, известен результат поиска
            if(mas_table[mid]==SearchValue)
            {
                //если совпадает центральное число, то менять ничего не надо
            }
            else if(mas_table[mid+1]==SearchValue)
            {//если искомым оказалось число справо, то мы сдвинем центральный элемент вправо
                mid++;//сдвигаем вправо на один элемент
            }
            else //ничего не было найдено
            {
                mid=-1;//ставим заведомо невозможное значение номера элемента
            }

            if(mid!=-1)//если значение вообще было найдено в массиве
            {
                //элемент с таким значением найден
                //идем влево от него, пока слева будут совпадения
                if(mid>0)//если мы не в самом левом углу
                {
                    int index=mid-1;//начинаем с элемента, который стоит слева
                    while(mas_table[index]==SearchValue)
                    {
                        if(index==0)//если мы дошли до левой границы, то выходим
                        {
                            index--;
                            break;
                        }
                        index--;//сдвигаем ииндекс влево
                        //также выход из цикла произойдет, как только мы наткнемся на элемент, который не равен искомому
                    }
                    //так как мы сдвинулись на неправильный элемент, сдвигаемся обратно вправо
                    index++;

                    //если мы попали сюда, значит найден крайний левый элемент, который совпадает с искомым

                    for (int i=index;i<mid;i++)//идем по всем индексам
                    {

                        SearchCount++;
                        ui->tableWidget->item(i,0)->setBackgroundColor(Qt::green);

                        if (SearchedItemsNumbers!="")
                        {
                            SearchedItemsNumbers.append(", ");
                        }
                        SearchedItemsNumbers.append(QString::number(i+1));

                    }
                }

                //добавляем центральный элемент
                SearchCount++;
                ui->tableWidget->item(mid,0)->setBackgroundColor(Qt::green);

                if(SearchedItemsNumbers!="")
                {
                    SearchedItemsNumbers.append(", ");
                }
                SearchedItemsNumbers.append(QString::number(mid+1));

                //идем вправо от него, пока справа будут совпадения
                if(mid<size-1)//если мы не в самом правом углу
                {
                    int index=mid+1;//начинаем с элемента, который стоит слева
                    while(mas_table[index]==SearchValue)
                    {
                        if(index==size-1)//если мы дошли до правой границы, то выходим
                        {
                            index++;
                            break;
                        }
                        index++;//сдвигаем ииндекс вправо
                        //также выход из цикла произойдет, как только мы наткнемся на элемент, который не равен искомому
                    }
                    //так как мы сдвинулись на неправильный элемент, сдвигаемся обратно влево
                    index--;

                    //если мы попали сюда, значит найден крайний правый элемент, который совпадает с искомым

                    for (int i=mid+1;i<=index;i++)//идем по всем индексам
                    {

                        SearchCount++;
                        ui->tableWidget->item(i,0)->setBackgroundColor(Qt::green);

                        if (SearchedItemsNumbers!="")
                        {
                            SearchedItemsNumbers.append(", ");
                        }
                        SearchedItemsNumbers.append(QString::number(i+1));

                    }
                }
            }
            //else
            //{
            //SearchedItemsNumbers="Не нашлось";
            //}
        }
        ui->label_SearchCountValue->setNum(SearchCount);
        QPalette pal=ui->label_SearchCountValue->palette();
        pal.setColor(QPalette::WindowText, Qt::black);
        ui->label_SearchCountValue->setPalette(pal);
        //ui->lineEdit_SearchItemsNumbers->setText(SearchedItemsNumbers);
        ui->textEdit->setText(SearchedItemsNumbers);
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }

    delete [] mas_table;
    mas_table=nullptr;
    no_auto_change=true;

}


void MainWindow::on_pushButton_saveTXT_clicked() //сохранение таблицы в текстовом формате
{
    no_auto_change=false;
    bool flag;//признак успешного преобразования ячейки
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    //формирование массива
    for (int i=0;i<size;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        QString fileName; //имя файла
        fileName=QFileDialog::getSaveFileName(this, tr("Сохранить в формате TXT*"), "D:\\nnn", tr("Text files (*.txt)"));

        if (fileName.isEmpty())
        {
            QMessageBox::information(this, "Ошибка", "Файл не выбран", QMessageBox::Ok);
        }
        else
        {
            QFile file;
            file.setFileName(fileName);
            file.open(QIODevice::WriteOnly);

            QString str;
            int size=ui->spinBox_row->value();
            str.setNum(size);
            str.append("\n"); //добавляем перевод строки

            file.write(str.toUtf8());

            for (int i=0;i<size;i++)
            {
                if (ui->tableWidget->item(i,0)==nullptr)
                {
                    QTableWidgetItem *ti;
                    ti=new QTableWidgetItem;
                    ui->tableWidget->setItem(i,0,ti);
                }
                str=ui->tableWidget->item(i,0)->text();
                str.append("\n"); //добавляем перевод строки
                file.write(str.toUtf8());
            }

            file.close();
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }
    no_auto_change=true;
}

void MainWindow::on_pushButton_openTXT_clicked() //открытие txt файла
{
    QString fileName; //имя файла
    fileName=QFileDialog::getOpenFileName(this, tr("Открыть в формате TXT*"), "D:\\nnn", tr("Text files (*.txt)"));

    if (fileName.isEmpty())
    {
        QMessageBox::information(this, "Ошибка", "Файл не выбран", QMessageBox::Ok);
    }
    else
    {
        QFile file;
        file.setFileName(fileName);
        file.open(QIODevice::ReadOnly);

        int size_of_mas=0; //переменная, хранящая количество элементов в считываемом массиве
        QString line=file.readLine(); //переменная для считывания строк файла
        bool flag=false;
        size_of_mas=line.toInt(&flag);
        if (!flag || size_of_mas<=0)
        {
            QMessageBox::information(this, "Ошибка", "В файле содержатся некорректные данные");
            return;
        }

        int *mas_temp=new int[size_of_mas]; //временный массив для хранения массива из файла
        int countelements=0; //переменная, которая будет хранить количество элементов массива из файла

        bool fl=true;
        while(!file.atEnd())
        {
            QString str=file.readLine();
            mas_temp[countelements]=str.remove("\n").toInt(&flag);

            if (!flag)
            {
                QMessageBox::information(this, "Ошибка", "В файле содержатся некорректные данные", QMessageBox::Ok);
                delete [] mas_temp;
                return;
            }

            countelements+=1;
            if (countelements>size_of_mas)
            {
                QMessageBox::information(this, "Ошибка", "В файле хранится элементов больше, чем их задано", QMessageBox::Ok);
                delete [] mas_temp;
                fl=false;
                break;
            }

        }
        if (countelements==size_of_mas)
        {
            ui->spinBox_row->setValue(size_of_mas);
            for (int i=0;i<size_of_mas;i++)
            {
                if (ui->tableWidget->item(i,0)==nullptr)
                {
                    QTableWidgetItem * ti;
                    ti = new QTableWidgetItem;
                    ui->tableWidget->setItem(i, 0, ti);
                }
                ui->tableWidget->item(i, 0)->setText(QString::number(mas_temp[i]));
            }
            delete [] mas_temp;
            file.close();
        }
        else
        {
            if (fl)
            {
                QMessageBox::information(this, "Ошибка", "Из файла были удалены некоторые элементы массива", QMessageBox::Ok);
                delete [] mas_temp;
                return;
            }
        }
    }
}

void MainWindow::on_pushButton_saveBIN_clicked() //сохранение файла в бинарном формате
{
    no_auto_change=false;
    bool flag;//признак успешного преобразования ячейки
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    //формирование массива
    for (int i=0;i<size;i++)
    {
        if (ui->tableWidget->item(i,0)==nullptr)
        {
            gl_flag=false;//как минимум одна ячейка не определена
            QTableWidgetItem * ti;//добавление памяти
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,ti);
            ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
        }
        else
        {
            mas_table[i]=ui->tableWidget->item(i,0)->text().toInt(&flag);
            if (flag)
            {
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::white);
            }
            else
            {
                gl_flag=false;//как минимум одна ячейка содержит ошибочные данные
                ui->tableWidget->item(i,0)->setBackgroundColor(Qt::red);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            }
        }
    }

    if (gl_flag)
    {//массив сформирован
        //работа с массивом
        QString fileName; //имя файла
        fileName=QFileDialog::getSaveFileName(this, tr("Сохранить в формате BIN*"), "D:\\nnn", tr("Binary files (*.bin)"));

        if (fileName.isEmpty())
        {
            QMessageBox::information(this, "Ошибка", "Файл не выбран", QMessageBox::Ok);
        }
        else
        {
            QFile file;
            file.setFileName(fileName);
            file.open(QIODevice::WriteOnly);

            char *mas;
            int size_int=sizeof(int);
            mas=new char[size_int];


            QString str;
            int size=ui->spinBox_row->value();
            memcpy(mas,&size,size_t(size_int));
            file.write(mas,size_int);

            for (int i=0;i<size;i++)
            {
                if (ui->tableWidget->item(i,0)==nullptr)
                {
                    QTableWidgetItem *ti;
                    ti=new QTableWidgetItem;
                    ui->tableWidget->setItem(i,0,ti);
                }
                int tmp=ui->tableWidget->item(i,0)->text().toInt();
                memcpy(mas,&tmp,size_t(size_int));
                file.write(mas,size_int);
            }

            file.close();
            delete [] mas;
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Таблица содержит ячейки с некорректными значениями.",QMessageBox::Ok);
    }
    no_auto_change=true;

}

void MainWindow::on_pushButton_openBIN_clicked() //открытие файла в бинарном формате
{
    QString fileName; //имя файла
    fileName=QFileDialog::getOpenFileName(this, tr("Открыть в формате BIN*"), "D:\\nnn", tr("Binary files (*.bin)"));

    if (fileName.isEmpty())
    {
        QMessageBox::information(this, "Ошибка", "Файл не выбран", QMessageBox::Ok);
    }
    else
    {
        QFile file;
        file.setFileName(fileName);
        file.open(QIODevice::ReadOnly);

        char *mas;
        int size_int=sizeof(int);
        mas=new char[size_int];

        int size_new=(int(file.size())/size_int)-1;
        int size,tmp;
        file.read(mas,size_int);
        memcpy(&size,mas,size_t(size_int));
        if (size!=size_new or (file.size()) % 4!=0)
        {
            QMessageBox::information(this, "Ошибка", "В файле содержатся некорректные данные", QMessageBox::Ok);
            delete [] mas;
            return;

        }

        //        if ((file.size()+4) % 4!=0)
        //        {
        //            QMessageBox::information(this, "Ошибка", "Данные файла были отредактированы", QMessageBox::Ok);
        //            delete [] mas;
        //            return;
        //        }
        if (size<=0)
        {
            QMessageBox::information(this, "Ошибка", "В бинарном файле некорректные данные", QMessageBox::Ok);
            delete [] mas;
            return;
        }
        else
        {
            ui->spinBox_row->setValue(size);
        }

        //size=(int(file.size())/size_int)-1;
        //можно не хранить размер таблицы, а вычислить его
        //но тогда надо убрать запись и чтение, а также убрать -1

        for (int i=0;i<size;i++)
        {
            if (ui->tableWidget->item(i,0)==nullptr)
            {
                QTableWidgetItem *ti;
                ti=new QTableWidgetItem;
                ui->tableWidget->setItem(i,0,ti);
            }
            file.read(mas,size_int);
            memcpy(&tmp,mas,size_t(size_int));
            ui->spinBox_row->setValue(size);
            ui->tableWidget->item(i,0)->setText(QString::number(tmp));
        }

        file.close();
        delete [] mas;
    }
}

