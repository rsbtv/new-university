#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog)//конструктор
{
    ui->setupUi(this);

    this->setWindowTitle("Значения");//задаём имя диалоговому окну
    fl_ = false;

    size=ui->tableWidget_->rowCount();
    mas=new int [size];
}

Dialog::~Dialog()//деструктор
{
    delete ui;
}

void Dialog::on_pushButton_random_clicked()
{
    no_auto_change=false;
    int row = ui->tableWidget_->rowCount();
    int val;

    for (int i=0; i<row; i++)//работа с массивом
    {
            if (ui->tableWidget_->item(i,0)==nullptr)
            {//расширяет память для задачи значения в ячейке
                QTableWidgetItem * ti;
                ti = new QTableWidgetItem;
                ui->tableWidget_->setItem(i,0,ti);
            }
            ui->tableWidget_->item(i,0)->setBackgroundColor(Qt::white);
            val=rand()%200-100;//заполняет ячейки рандомными значениями от 0 до 699
            ui->tableWidget_->item(i,0)->setText(QString::number(val));
    }

    //авто вычисление всех значений при рандомном вводе
    no_auto_change=true;
}

void Dialog::on_pushButton_clear_clicked()
{
    no_auto_change=false;
    //очищаем таблицу со значениями
    int row=ui->tableWidget_->rowCount();
    if (row>0)//если строчек больше нуля
    {
            ui->spinBox_toch->setValue(2);
        ui->tableWidget_->item(0,0)->setText("");//очищаем первую строку
        ui->tableWidget_->item(1,0)->setText("");
    }
    no_auto_change=true;
}

void Dialog::on_pushButton_close_clicked()
{
     close();//закрываем окно (тогда вернёться флаг false в getfl)
}

void Dialog::on_pushButton_ris_clicked()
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

void Dialog::on_spinBox_toch_valueChanged(int arg1)
{
    ui->tableWidget_->setRowCount(arg1);
    size = arg1;//записываем новый размер массива
    if (mas != nullptr)//очищаем память
        delete [] mas;
    mas=new int [size];
}

void Dialog::on_tableWidget__itemChanged(QTableWidgetItem *item)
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

void Dialog::getMas(int &siz, int *&mass)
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

bool Dialog::getfl()
{
    return fl_;
}
