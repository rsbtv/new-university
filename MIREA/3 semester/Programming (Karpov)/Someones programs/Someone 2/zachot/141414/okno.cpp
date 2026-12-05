#include "okno.h"
#include "ui_okno.h"

okno::okno(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::okno)//конструктор
{
//    ui->setupUi(this);
    no_auto_change=true;
}

okno::~okno()//деструктор
{
    delete ui;
}

void okno::on_pushButton_close_clicked()
{
    close();
}


void okno::on_pushButton_clear_clicked()
{
    no_auto_change=false;
    //очищаем таблицу со значениями
    int row=ui->tableWidget_->rowCount();
    int i=row;
    if (row>0)
    {
        while (i > 1)
        {
            ui->spinBox_toch->setValue(ui->spinBox_toch->value()-1);
            i--;
        }
        ui->tableWidget_->item(0,0)->setText("");
    }
    no_auto_change=true;
}

void okno::on_pushButton_random_clicked()
{
    no_auto_change=false;
    int row = ui->tableWidget_->rowCount();
    int val;

    for (int i=0; i<row; i++)//работа с массивом
    {
        for (int j=0;j<2;j++)
        {
            if (ui->tableWidget_->item(i,0)==nullptr)
            {//расширяет память для задачи значения в ячейке
                QTableWidgetItem * ti;
                ti = new QTableWidgetItem;
                ui->tableWidget_->setItem(i,0,ti);
            }
            ui->tableWidget_->item(i,0)->setBackgroundColor(Qt::white);
            val=rand()%201-100;//заполняет ячейки рандомными значениями от -100 до 100
            ui->tableWidget_->item(i,0)->setText(QString::number(val));
        }
    }

    //авто вычисление всех значений при рандомном вводе
    no_auto_change=true;
}

void okno::on_spinBox_toch_valueChanged(const int &arg1)
{
    ui->tableWidget_->setRowCount(arg1);
    size = arg1;//записываем новый размер массива
}

void okno::on_pushButton_ris_clicked()
{
    int k;
    QString str;
    bool fl;

    mas = new int [ui->spinBox_toch->value()*2];
    k=ui->spinBox_toch->value();
    fl=true;

    for (int i=0;i<k;i++)
    {
        if (fl)
        {
            str.clear();
            if (ui->tableWidget_->item(i,0)==nullptr)
            {
                QTableWidgetItem *item;
                item = new QTableWidgetItem;
                ui->tableWidget_->setItem(i,0,item);
                fl=false;
            }
            else
            {
                str.append(ui->tableWidget_->item(i,0)->text());
                str.toInt(&fl);
            }
        }
        if (fl)
        {
            str.clear();
            if (ui->tableWidget_->item(i,1)==nullptr)
            {
                QTableWidgetItem *item;
                item = new QTableWidgetItem;
                ui->tableWidget_->setItem(i,1,item);
                fl=false;
            }
            else
            {
                str.append(ui->tableWidget_->item(i,1)->text());
                str.toInt(&fl);
            }
        }
    }
    if (fl)
    {
        this->close();
    }
    else
    {
        QMessageBox::warning(this, "Ошибка", "Что-то пошло не так");
    }
}

void okno::getMas(int &siz, int *&mass)
{
    siz=ui->spinBox_toch->value();

    if(mass !=nullptr)
    {
        delete [] mass;
        mass=nullptr;
    }
    mass = new int [siz*2];

    for (int i=0;i<siz;i++)
    {
        mass[i]=ui->tableWidget_->item(i,0)->text().toInt();
        mass[i+size]=ui->tableWidget_->item(i,1)->text().toInt();
    }
}

bool okno::getfl()
{
    return fl_;
}
