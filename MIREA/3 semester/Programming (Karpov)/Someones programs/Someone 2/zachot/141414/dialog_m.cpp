#include "dialog_m.h"
#include "ui_dialog_m.h"

Dialog_m::Dialog_m(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_m)//конструктор
{
    ui->setupUi(this);
    this->setWindowTitle("Координаты для точек");//задаём имя диалоговому окну
    fl_ = false;

    size=ui->tableWidget_->rowCount();
    mas=new int [size];
}

Dialog_m::~Dialog_m()//деструктор
{
    delete ui;
}

void Dialog_m::on_spinBox_toch_valueChanged(int arg1)//смена размера массива
{
    ui->tableWidget_->setRowCount(arg1);
    size = arg1;//записываем новый размер массива
    if (mas != nullptr)//очищаем память
        delete [] mas;
    mas=new int [size];
}

void Dialog_m::on_pushButton_random_clicked()//заполнение рандомными значениями
{
    no_auto_change=false;
    int row = ui->tableWidget_->rowCount();
    int val;

    for (int i=0; i<row; i++)//работа с массивом
    {
        for (int j=0;j<2;j++)
        {
            if (ui->tableWidget_->item(i,j)==nullptr)
            {//расширяет память для задачи значения в ячейке
                QTableWidgetItem * ti;
                ti = new QTableWidgetItem;
                ui->tableWidget_->setItem(i,j,ti);
            }
            ui->tableWidget_->item(i,j)->setBackgroundColor(Qt::white);
            val=rand()%700;//заполняет ячейки рандомными значениями от 0 до 699
            ui->tableWidget_->item(i,j)->setText(QString::number(val));
        }
    }

    //авто вычисление всех значений при рандомном вводе
    no_auto_change=true;
}

void Dialog_m::on_pushButton_clear_clicked()//очистка
{
    no_auto_change=false;
    //очищаем таблицу со значениями
    int row=ui->tableWidget_->rowCount();
    int i=row;
    if (row>0)//если строчек больше нуля
    {
        while (i > 1)//уменьшаем кол-вл строк до одной
        {
            ui->spinBox_toch->setValue(ui->spinBox_toch->value()-1);
            i--;
        }
        ui->tableWidget_->item(0,0)->setText("");//очищаем первую строку
    }
    no_auto_change=true;
}

void Dialog_m::on_pushButton_close_clicked()//отмена
{
    close();//закрываем окно (тогда вернёться флаг false в getfl)
}

void Dialog_m::on_pushButton_ris_clicked()//рисование
{
    no_auto_change=false;
    int k;
    QString str;
    bool fl;

    mas = new int [ui->spinBox_toch->value()];//задаём рамер массива (количество точек умноженное на 2 (их Х и Y))
    k=ui->spinBox_toch->value();//считываем кол-во точек
    fl=true;
    bool gl_flag=true;//признак успешного формирования массива из таблицы

    for (int i=0; i<k; i++)//работа с массивом
    {
        if (ui->tableWidget_->item(i,0)==nullptr)//существует ли значение точки
        {//не существует
            //создаём
            QTableWidgetItem * ti;//добавление памяти
            ti = new QTableWidgetItem;
            ui->tableWidget_->setItem(i,0,ti);
            ui->tableWidget_->item(i,0)->setBackgroundColor(Qt::red);//окрашиваем в красный, т к она пустая
            if(gl_flag)//переходим к первой ячейке с оштбкой
                ui->tableWidget_->scrollToItem(ui->tableWidget_->item(i,0));//для перехода к первой строке с ошибкой

            //задаём значение ошибки (пустая ячейка)
            gl_flag=false;//ошибка присутствует
        }
        else
        {//если всё окей и у ячейки есть значение
            mas[i]=ui->tableWidget_->item(i,0)->text().toInt(&fl);//считываем это значение

            if (mas[i]<0 || mas[i]>1800)//если оно не удовлетворяет условию выдаём флаг ошибки
                fl=false;

            if (fl)//проверка верное ли значение в ячейке
                ui->tableWidget_->item(i,0)->setBackgroundColor(Qt::white);//всё окей, ячейка остаётся белой
            else
            {
                if(gl_flag)
                    ui->tableWidget_->scrollToItem(ui->tableWidget_->item(i,0));//для перехода к первой строке с ошибкой
                gl_flag=false;//как минимум одна ячнйка содержит ошибочные данные
                ui->tableWidget_->item(i,0)->setBackgroundColor(Qt::red);//всё плохо, ячейка - красная
            }
        }
    }

    if (gl_flag)//проверка верности введённых данных
    {
        fl_=true;//getfl вернёт тру
        this->close();//закрываем окно
    }
    else
    {
        fl_=false;//getfl вернут фолс
        QMessageBox::warning(this, "Ошибка", "Что-то пошло не так. Проверьте данные введённые в таблицу");//выводим ошибку
    }
    no_auto_change=true;
}

void Dialog_m::getMas(int &siz, int *&mass)//геттер массива
{
    siz=ui->spinBox_toch->value();//считываем размер массива

    if(mass !=nullptr)//очищаем, еслив всё плохо
    {
        delete [] mass;
        mass=nullptr;
    }
    mass = new int [siz];//задаём нью размер массива

    for (int i=0;i<siz;i++)//задаём значения массиву
    {
        mass[i]=ui->tableWidget_->item(i,0)->text().toInt();
    }
}

bool Dialog_m::getfl()//геттер флага
{
    return fl_;//возвращаем значени флага
}

void Dialog_m::on_tableWidget__itemChanged(QTableWidgetItem *item)//при изменении значения ячейки
{
    if (no_auto_change)
    {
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
        }
    }
}


