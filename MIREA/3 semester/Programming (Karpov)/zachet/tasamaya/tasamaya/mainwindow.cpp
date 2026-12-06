#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    no_auto_change = true;
    //количество строк и столбцов при старте
    ui->tableWidget->setRowCount(1);
    ui->tableWidget->setColumnCount(1);
    ui->spinBox_Column->setValue(1);
    //
    ui->label_Max->hide();
    ui->label_Min->hide();
    ui->label_Average->hide();
    ui->label_search->hide();
    ui->label_search_kol->hide();
    ui->comboBox_search->hide();
    ui->spinBox_Column->setMaximum(MAX_MAS_SIZE);//устанавливаем максимум для спинбокса


}

MainWindow::~MainWindow()
{
    delete ui;

}


void MainWindow::on_pushButton_AddSt_clicked()//добавляем столбец
{
    ui->spinBox_Column->setValue(ui->spinBox_Column->value()+1);
    ui->label_Max->hide();
    ui->label_Min->hide();
    ui->label_Average->hide();
    ui->label_search->hide();
    ui->label_search_kol->hide();
    ui->comboBox_search->hide();
}

void MainWindow::on_pushButton_DelSt_clicked()//удаляем столбец
{
    ui->spinBox_Column->setValue(ui->spinBox_Column->value()-1);
    ui->label_Max->hide();
    ui->label_Min->hide();
    ui->label_Average->hide();
    ui->label_search->hide();
    ui->label_search_kol->hide();
    ui->comboBox_search->hide();
}

void MainWindow::on_spinBox_Column_valueChanged(int arg1)//изменение количества столбцов
{
    ui->tableWidget->setColumnCount(arg1);
    ui->label_Max->hide();
    ui->label_Min->hide();
    ui->label_Average->hide();
    ui->label_search->hide();
    ui->label_search_kol->hide();
    ui->comboBox_search->hide();
}



void MainWindow::on_pushButton_Random_clicked()//функция рандомного заоплнения ячеек
{
    ui->label_Max->hide();
    ui->label_Min->hide();
    ui->label_Average->hide();
    ui->label_search->hide();
    ui->label_search_kol->hide();
    ui->comboBox_search->hide();
    no_auto_change = false;
    int column = ui->tableWidget->columnCount();
    int val;


    for (int j=0;j<column;j++)
    {
        if (ui->tableWidget->item(0,j)==nullptr)
        {
            QTableWidgetItem *ti;
            ti = new QTableWidgetItem;
            ui->tableWidget->setItem(0,j,ti);
        }
        ui->tableWidget->item(0,j)->setBackgroundColor(Qt::white);
        val=rand()%201-100;
        ui->tableWidget->item(0,j)->setText(QString::number(val));
    }
    no_auto_change=true;
}

void MainWindow::on_tableWidget_cellChanged(int row, int column)//изменили ячейку
{
    ui->label_Max->hide();
    ui->label_Min->hide();
    ui->label_Average->hide();
    ui->label_search->hide();
    ui->label_search_kol->hide();
    ui->comboBox_search->hide();
    if (no_auto_change)
    {
    bool flag;

    ui->tableWidget->item(row,column)->text().toInt(&flag);
    //перекрашивание ячеек
    if (flag)
        ui->tableWidget->item(row,column)->setBackgroundColor(Qt::white);
    else
        ui->tableWidget->item(row,column)->setBackgroundColor(Qt::red);
    }
}


void MainWindow::on_pushButton_Max_clicked()//кнопка поиска максимума
{
    no_auto_change=false;
    bool flag;
    bool f=true;
    int max;
    int tec;
    int column = ui->tableWidget->columnCount();
    if (column!=0)
    {

        if (ui->tableWidget->item(0,0) != nullptr)
        {
            max=ui->tableWidget->item(0,0)->text().toInt(&flag);
            if (flag)
            {
                for (int j=0;j<column;j++)
                {
                    if (not f)
                    {

                        break;

                    }
                    if (ui->tableWidget->item(0,j) != nullptr)
                    {
                        tec=ui->tableWidget->item(0,j)->text().toInt(&flag);
                        if (flag)
                        {
                            if (max<tec)
                                max=tec;
                        }
                        else
                        {
                            for (int i=0;i<column;i++)
                            {
                                if (ui->tableWidget->item(0,i) == nullptr)
                                {
                                    QTableWidgetItem *ti;
                                    ti = new QTableWidgetItem;
                                    ui->tableWidget->setItem(0,i,ti);
                                    ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                                }
                            }
                            ui->tableWidget->selectColumn(j);
                            ui->tableWidget->scrollToItem(ui->tableWidget->item(0, j));
                            QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
                            f=false;

                        }

                    }
                    else
                    {
                        for (int i=0;i<column;i++)
                        {
                            if (ui->tableWidget->item(0,i) == nullptr)
                            {
                                QTableWidgetItem *ti;
                                ti = new QTableWidgetItem;
                                ui->tableWidget->setItem(0,i,ti);
                                ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                            }
                        }
                        ui->tableWidget->selectColumn(j);
                        ui->tableWidget->scrollToItem(ui->tableWidget->item(0, j));
                        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены",QMessageBox::Ok);
                        f=false;

                        break;

                    }

                }
                if (f)
                {
                    ui->label_Max->setNum(max);
                    ui->label_Max->show();
                }
            }
            else
            {
                for (int i=0;i<column;i++)
                {
                    if (ui->tableWidget->item(0,i) == nullptr)
                    {
                        QTableWidgetItem *ti;
                        ti = new QTableWidgetItem;
                        ui->tableWidget->setItem(0,i,ti);
                        ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                    }
                }
                ui->tableWidget->selectColumn(0);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, 0));
                QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
            }
        }
        else
        {
            for (int i=0;i<column;i++)
            {
                if (ui->tableWidget->item(0,i) == nullptr)
                {
                    QTableWidgetItem *ti;
                    ti = new QTableWidgetItem;
                    ui->tableWidget->setItem(0,i,ti);
                    ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                }
            }
            ui->tableWidget->selectColumn(0);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(0, 0));
            QMessageBox::information(this,"Ошибка","Не все ячейки заполнены",QMessageBox::Ok);
        }

    }
    else
    {
        QMessageBox::information(this,"Ошибка","Ни одной ячейки не создано",QMessageBox::Ok);
    }
    no_auto_change=true;

}

void MainWindow::on_pushButton_Min_clicked()//кнопка поиска минимума
{
    no_auto_change=false;
    bool flag;
    bool f=true;
    int min;
    int tec;
    int column = ui->tableWidget->columnCount();
    if (column!=0)
    {

        if (ui->tableWidget->item(0,0) != nullptr)
        {
            min=ui->tableWidget->item(0,0)->text().toInt(&flag);
            if (flag)
            {
                for (int j=0;j<column;j++)
                {
                    if (not f)
                    {
                        break;
                    }
                    if (ui->tableWidget->item(0,j) != nullptr)
                    {
                        tec=ui->tableWidget->item(0,j)->text().toInt(&flag);
                        if (flag)
                        {
                            if (min>tec)
                                min=tec;
                        }
                        else
                        {
                            for (int i=0;i<column;i++)
                            {
                                if (ui->tableWidget->item(0,i) == nullptr)
                                {
                                    QTableWidgetItem *ti;
                                    ti = new QTableWidgetItem;
                                    ui->tableWidget->setItem(0,i,ti);
                                    ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                                }
                            }
                            ui->tableWidget->selectColumn(j);
                            ui->tableWidget->scrollToItem(ui->tableWidget->item(0, j));
                            QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
                            f=false;
                        }

                    }
                    else
                    {
                        for (int i=0;i<column;i++)
                        {
                            if (ui->tableWidget->item(0,i) == nullptr)
                            {
                                QTableWidgetItem *ti;
                                ti = new QTableWidgetItem;
                                ui->tableWidget->setItem(0,i,ti);
                                ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                            }
                        }
                        ui->tableWidget->selectColumn(j);
                        ui->tableWidget->scrollToItem(ui->tableWidget->item(0, j));
                        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены",QMessageBox::Ok);
                        f=false;
                        break;
                    }

                }
                if (f)
                {
                    ui->label_Min->setNum(min);
                    ui->label_Min->show();
                }
            }
            else
            {
                for (int i=0;i<column;i++)
                {
                    if (ui->tableWidget->item(0,i) == nullptr)
                    {
                        QTableWidgetItem *ti;
                        ti = new QTableWidgetItem;
                        ui->tableWidget->setItem(0,i,ti);
                        ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                    }
                }
                ui->tableWidget->selectColumn(0);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, 0));
                QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
            }
        }
        else
        {
            for (int i=0;i<column;i++)
            {
                if (ui->tableWidget->item(0,i) == nullptr)
                {
                    QTableWidgetItem *ti;
                    ti = new QTableWidgetItem;
                    ui->tableWidget->setItem(0,i,ti);
                    ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                }
            }
            ui->tableWidget->selectColumn(0);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(0, 0));
            QMessageBox::information(this,"Ошибка","Не все ячейки заполнены",QMessageBox::Ok);
        }

    }
    else
    {
        QMessageBox::information(this,"Ошибка","Ни одной ячейки не создано",QMessageBox::Ok);
    }
    no_auto_change=true;



}

void MainWindow::on_pushButton_Average_clicked()//кнопка поиска среднего значения
{
    no_auto_change=false;
    bool flag;
    bool f=true;
    int Average=0;
    int column = ui->tableWidget->columnCount();
    if (column!=0)
    {
        for (int j=0;j<column;j++)
        {
            if (not f)
            {
                break;
            }
            if (ui->tableWidget->item(0,j) != nullptr)
            {
                ui->tableWidget->item(0,j)->text().toInt(&flag);
                if (flag)
                {
                    Average+=ui->tableWidget->item(0,j)->text().toInt();
                }
                else
                {

                    for (int i=0;i<column;i++)
                    {
                        if (ui->tableWidget->item(0,i) == nullptr)
                        {
                            QTableWidgetItem *ti;
                            ti = new QTableWidgetItem;
                            ui->tableWidget->setItem(0,i,ti);
                            ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                        }
                    }
                    ui->tableWidget->selectColumn(j);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0, j));
                    QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
                    f=false;
                }
            }
            else
            {
                for (int i=0;i<column;i++)
                {
                    if (ui->tableWidget->item(0,i) == nullptr)
                    {
                        QTableWidgetItem *ti;
                        ti = new QTableWidgetItem;
                        ui->tableWidget->setItem(0,i,ti);
                        ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);

                    }
                }
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, j));
                QMessageBox::information(this,"Ошибка","Не все ячейки заполнены",QMessageBox::Ok);
                f=false;
                break;
            }

        }
        if (f)
        {
            Average/=column;
            ui->label_Average->setNum(Average);
            ui->label_Average->show();
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Ни одной ячейки не создано",QMessageBox::Ok);
    }
    no_auto_change=true;

}



void MainWindow::on_pushButton_Puzir_clicked()//сортировка пузырем
{
    no_auto_change=false;
    int column = ui->tableWidget->columnCount();
    bool flag=true;
    int prom;
    bool flag1=true;

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    try
    {
        mas_table = new int[column];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        flag = false;
        flag1 = false;
    }
    if (flag)
    {
        for (int j=0;j<column;j++)
        {

            if (ui->tableWidget->item(0,j)==nullptr)
            {
                flag=false;//как минимум одна ячейка без значений
                QTableWidgetItem *ti;//создали указатель
                ti = new QTableWidgetItem;//выделили память
                ui->tableWidget->setItem(0,j,ti);//поместили ячейку в таблицу
                ui->tableWidget->item(0,j)->setBackgroundColor(Qt::red);
            }
            else
            {
                mas_table[j]=ui->tableWidget->item(0,j)->text().toInt(&flag);


            }
            if (!flag)
            {
                flag1=false;
                ui->tableWidget->selectColumn(j);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, j));
                break;
            }
         }
    }

    if (flag1)
    {
        for (int j=0;j<column-1;j++)
            for (int j=0;j<column-1;j++)
                if (mas_table[j]>mas_table[j+1])
                {
                    prom=mas_table[j];
                    mas_table[j]=mas_table[j+1];
                    mas_table[j+1]=prom;
                    ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
                    ui->tableWidget->item(0,j+1)->setText(QString::number(mas_table[j+1]));
                }
    }
    else
    {

        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
    }
    no_auto_change=true;
}


void MainWindow::on_pushButton_Gnom_clicked()//гномья сортировка
{
    no_auto_change=false;
    int column=ui->tableWidget->columnCount();
    bool flag=true;
    bool flag1=true;
    int prom;
    int j=1;
    int f=2;

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    try
    {
        mas_table = new int[column];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        flag = false;
        flag1 = false;
    }

    if (flag)
    {
        for (int i=0;i<column;i++)
        {
            if (ui->tableWidget->item(0,i)==nullptr)
            {
                flag=false;//как минимум одна ячейка без значений
                QTableWidgetItem *ti;//создали указатель
                ti = new QTableWidgetItem;//выделили память
                ui->tableWidget->setItem(0,i,ti);//поместили ячейку в таблицу
                ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);
            }
            else
            {
                mas_table[i]=ui->tableWidget->item(0,i)->text().toInt(&flag);
            }
            if (!flag)
            {
                flag1=false;
                ui->tableWidget->selectColumn(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, i));
                break;
            }
        }
    }
    if (flag1)
    {
        while (j<column)
        {
            if (mas_table[j-1]<=mas_table[j])
            {
                j=f;
                f++;
            }
            else
            {
                prom=mas_table[j];
                mas_table[j]=mas_table[j-1];
                mas_table[j-1]=prom;
                ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
                ui->tableWidget->item(0,j-1)->setText(QString::number(mas_table[j-1]));
                j--;
                if (j==0)
                {
                    j=f;
                    f++;
                }
            }
        }

    }
    else
    {
        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
    }
    no_auto_change=true;
}

void qsort(int mass[],int first,int last)//рекурсивный алгоритм быстрой сортировки
{
    int pivot,j,temp,i;

     if(first<last){
         pivot=first;
         i=first;
         j=last;

         while(i<j){
             while(mass[i]<=mass[pivot]&&i<last)
                 i++;
             while(mass[j]>mass[pivot])
                 j--;
             if(i<j){
                 temp=mass[i];
                  mass[i]=mass[j];
                  mass[j]=temp;
             }
         }

         temp=mass[pivot];
         mass[pivot]=mass[j];
         mass[j]=temp;
         qsort(mass,first,j-1);
         qsort(mass,j+1,last);

    }
}
void MainWindow::on_pushButton_fast_clicked()//быстрая сортировка
{
    no_auto_change=false;
    int column=ui->tableWidget->columnCount();
    bool flag=true;
    bool flag1=true;

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    try
    {
        mas_table = new int[column];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        flag = false;
        flag1 = false;
    }

    if (flag)
    {
        for (int i=0;i<column;i++)
        {
            if (ui->tableWidget->item(0,i)==nullptr)
            {
                flag=false;//как минимум одна ячейка без значений
                QTableWidgetItem *ti;//создали указатель
                ti = new QTableWidgetItem;//выделили память
                ui->tableWidget->setItem(0,i,ti);//поместили ячейку в таблицу
                ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);
            }
            else
            {
                mas_table[i]=ui->tableWidget->item(0,i)->text().toInt(&flag);
            }
            if (!flag)
            {
                flag1=false;
                ui->tableWidget->selectColumn(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, i));
                break;
            }
        }
    }

    if (flag1)
    {
        qsort(mas_table,0, column-1);
        for (int j = 0;j<column;j++)
        {
            ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
    }
    no_auto_change=true;
}

void MainWindow::on_pushButton_Monkey_clicked()//обезьянья сортировка
{
    no_auto_change=false;
    int column=ui->tableWidget->columnCount();
    bool flag=true;
    bool flag1=true;
    bool sorted=false;
    int prom;

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    try
    {
        mas_table = new int[column];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        flag = false;
        flag1 = false;
    }
    if (flag)
    {
        for (int i=0;i<column;i++)
        {
            if (ui->tableWidget->item(0,i)==nullptr)
            {
                flag=false;//как минимум одна ячейка без значений
                QTableWidgetItem *ti;//создали указатель
                ti = new QTableWidgetItem;//выделили память
                ui->tableWidget->setItem(0,i,ti);//поместили ячейку в таблицу
                ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);
            }
            else
            {
                mas_table[i]=ui->tableWidget->item(0,i)->text().toInt(&flag);
            }
            if (!flag)
            {
                flag1=false;
                ui->tableWidget->selectColumn(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, i));
                break;
            }
        }
    }

    if (flag1)
    {
        if (column<=10)
        {
            while(!sorted)
            {
                int i=rand()%column;
                int j=rand()%column;
                prom=mas_table[i];
                mas_table[i]=mas_table[j];
                mas_table[j]=prom;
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
        }
        else
        {
            QMessageBox::information(this,"Ошибка","Уменьшите количество ячеек (иначе сортировка будет выполняться очень долго), рекомендуемое количество: не более 10 ячеек",QMessageBox::Ok);
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
    }
    no_auto_change=true;
}

void MainWindow::on_pushButton_brush_clicked()//сортировка расческой
{
    no_auto_change=false;
    int column=ui->tableWidget->columnCount();
    bool flag=true;
    bool flag1=true;
    double s=1.247;
    int n=column;
    int prom;

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    try
    {
        mas_table = new int[column];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        flag = false;
        flag1 = false;
    }
    if (flag)
    {
        for (int i=0;i<column;i++)
        {
            if (ui->tableWidget->item(0,i)==nullptr)
            {
                flag=false;//как минимум одна ячейка без значений
                QTableWidgetItem *ti;//создали указатель
                ti = new QTableWidgetItem;//выделили память
                ui->tableWidget->setItem(0,i,ti);//поместили ячейку в таблицу
                ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);
            }
            else
            {
                mas_table[i]=ui->tableWidget->item(0,i)->text().toInt(&flag);
            }
            if (!flag)
            {
                flag1=false;
                ui->tableWidget->selectColumn(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, i));
                break;
            }
        }
    }

    if (flag1)
    {
        for (int j=0;j<column;j++)
        {
            n/=s;
            for (int j=0;j<column-n;j++)
            {
                if (mas_table[j]>mas_table[j+n])
                {
                    prom=mas_table[j];
                    mas_table[j]=mas_table[j+n];
                    mas_table[j+n]=prom;
                    ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));
                    ui->tableWidget->item(0,j+n)->setText(QString::number(mas_table[j+n]));
                }
            }
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
    }
    no_auto_change=true;
}

void MainWindow::on_pushButton_vstavki_clicked()//сортировка вставками
{
    no_auto_change=false;
    int column=ui->tableWidget->columnCount();
    bool flag=true;
    bool flag1=true;
    int prom;

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    try
    {
        mas_table = new int[column];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        flag = false;
        flag1 = false;
    }

    if (flag)
    {
        for (int i=0;i<column;i++)
        {
            if (ui->tableWidget->item(0,i)==nullptr)
            {
                flag=false;//как минимум одна ячейка без значений
                QTableWidgetItem *ti;//создали указатель
                ti = new QTableWidgetItem;//выделили память
                ui->tableWidget->setItem(0,i,ti);//поместили ячейку в таблицу
                ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);
            }
            else
            {
                mas_table[i]=ui->tableWidget->item(0,i)->text().toInt(&flag);
            }
            if (!flag)
            {
                flag1=false;
                ui->tableWidget->selectColumn(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, i));
                break;
            }
        }
    }

    if (flag1)
    {
        for(int i=1;i<column;i++)
        {
            for(int j=i;j>0 && mas_table[j-1]>mas_table[j];j--)
            {
                prom=mas_table[j];
                mas_table[j]=mas_table[j-1];
                mas_table[j-1]=prom;
                ui->tableWidget->item(0,j-1)->setText(QString::number(mas_table[j-1]));
                ui->tableWidget->item(0,j)->setText(QString::number(mas_table[j]));

            }
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
    }
    no_auto_change=true;
}

void MainWindow::on_pushButton_del_clicked()//удаление дубликатов
{
    no_auto_change=false;
    int column=ui->tableWidget->columnCount();
    bool flag=true;
    bool flag1=true;
    bool sorted=false;
    int n=0;

    //очищаем, что есть
    delete [] mas_table;
    mas_table=nullptr;

    try
    {
        mas_table = new int[column];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        flag = false;
        flag1 = false;
    }

    if (flag)
    {
        for (int i=0;i<column;i++)
        {
            if (ui->tableWidget->item(0,i)==nullptr)
            {
                flag=false;//как минимум одна ячейка без значений
                QTableWidgetItem *ti;//создали указатель
                ti = new QTableWidgetItem;//выделили память
                ui->tableWidget->setItem(0,i,ti);//поместили ячейку в таблицу
                ui->tableWidget->item(0,i)->setBackgroundColor(Qt::red);
            }
            else
            {
                mas_table[i]=ui->tableWidget->item(0,i)->text().toInt(&flag);
            }
            if (!flag)
            {
                flag1=false;
                ui->tableWidget->selectColumn(i);
                ui->tableWidget->scrollToItem(ui->tableWidget->item(0, i));
                break;
            }
        }
    }

    if (flag1)
    {
        sorted=true;
        for (int l=0;l<column-1;l++)
        {
            if (mas_table[l]>mas_table[l+1])
            {
                sorted=false;
            }
        }
        if (sorted)
        {
            for (int l=0;l<column-1;l++)
            {
                if (mas_table[l]==mas_table[l+1])
                {
                    ui->tableWidget->removeColumn(l-n);
                    ui->spinBox_Column->setValue(ui->spinBox_Column->value()-1);
                    n++;

                }

            }
        }
        else
        {
            QMessageBox::information(this,"Ошибка","Массив не отсортирован!",QMessageBox::Ok);
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","Не все ячейки заполнены числами",QMessageBox::Ok);
    }
    no_auto_change=true;
}

bool MainWindow::posled() // проверка на возрастание всех элементов в массиве
{
    bool flag = true;
    int column = ui->tableWidget->columnCount();

    for (int i = 1; i < column; i++)
    {
        if (mas_table[i] < mas_table[i - 1])
            flag = false;

    }
    return flag;
}

void MainWindow::on_comboBox_search_highlighted(const QString &arg1)//выделение ячеек при поиске
{
    int icheika = arg1.toInt() - 1;

    ui->tableWidget->selectColumn(icheika);
    ui->tableWidget->scrollToItem(ui->tableWidget->item(0, icheika));
}

void MainWindow::Bin_poisk(int search) // бинарный поиск
{
    ui->comboBox_search->clear();
    ui->label_search->setVisible(true);
    ui->comboBox_search->setVisible(true);

    int index = 0;
    int column = ui->spinBox_Column->value();
    int kol = 0;

    int average_index = 0, // переменная для хранения индекса среднего элемента массива
        first_index   = 0, // индекс первого элемента в массиве
        last_index    = column -1; // индекс последнего элемента в массиве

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
        while (mas_table[last_index] == search && last_index < column)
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

void MainWindow::line_poisk(int search) // линейный поиск
{
    ui->comboBox_search->clear();

    int index = 0;
    int column = ui->tableWidget->columnCount();
    int kol = 0;

    for (int i = 0; i < column; i++)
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

void MainWindow::on_pushButton_clicked()//кнопка поиска
{
    no_auto_change = false;

    int column = ui->tableWidget->columnCount();
    bool flag; // признак успешного преоб-я ячейки
    bool gl_flag = true;
    bool flag_error = false; // признак ошибочности формирования чего-л.

    try
    {
        mas_table = new int[column];
    }
    catch (std::bad_alloc&)
    {
        QMessageBox::information(this,"Ошибка","Невозможно выделить память.",QMessageBox::Ok);
        gl_flag = false;
    }


    if (gl_flag)
    {
        for (int i = 0; i < column; i++)
        {
            if (ui->tableWidget->item(0, i) == nullptr) // если ячейка не существует
            {
                gl_flag=false; //как минимум одна ячейка не определена
                QTableWidgetItem * ti; //создали указатель
                ti = new QTableWidgetItem; //выделили память
                ui->tableWidget->setItem(0, i, ti); //поместили ячейку в таблицу
                ui->tableWidget->item(0, i)->setBackgroundColor(Qt::red);

                if (!flag_error)
                {
                    ui->tableWidget->selectRow(i);
                    ui->tableWidget->scrollToItem(ui->tableWidget->item(0, i));
                }
                flag_error = true;
            }
            else
            {
                mas_table[i] = ui->tableWidget->item(0, i)->text().toInt(&flag);

                if (flag) // если конвертировалось в число
                {
                    ui->tableWidget->item(0, i)->setBackgroundColor(Qt::white);
                }
                else // если не конвертировалось в число
                {
                    if (!flag_error)
                    {
                        ui->tableWidget->selectRow(i);
                        ui->tableWidget->scrollToItem(ui->tableWidget->item(0, i));
                    }

                    flag_error = true;
                    gl_flag=false; //как минимум одна ячейка содержит ошибочные данные
                    ui->tableWidget->item(0, i)->setBackgroundColor(Qt::red);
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

void MainWindow::on_pushButton_zapolnit_clicked()//заполнить ячейки выбранным числом
{
    no_auto_change = false;

    int column = ui->tableWidget->columnCount();
    bool flag = true;
    int zn = ui->lineEdit_search->text().toInt(&flag);

    if (flag)
    {
        for (int i = 0; i < column; i++)
        {
            if (ui->tableWidget->item(0, i) != nullptr) // проверка сущ-я ячейки
            {
                ui->tableWidget->item(0, i)->setText(QString::number(zn));
                ui->tableWidget->item(0, i)->setBackgroundColor(Qt::white);

            }
            else // ячейка не существует
            {

                // cоздание
                QTableWidgetItem * ti; // создание указателя
                ti = new QTableWidgetItem; // выделение памяти
                ui->tableWidget->setItem(0, i, ti); // поместили ячейку в таблицу
                ui->tableWidget->item(0, i)->setText(QString::number(zn));
                ui->tableWidget->item(0, i)->setBackgroundColor(Qt::white);

            }
        }
    }
    else
    {
        QMessageBox::information(this,"Ошибка","В строку введено не число", QMessageBox::Ok);
    }

    no_auto_change = true;
}



void MainWindow::on_comboBox_otv_currentIndexChanged(int )
{
    int deistv = ui->comboBox_otv->currentIndex();
}
