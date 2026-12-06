#include "dialoginputpoints.h"
#include "ui_dialoginputpoints.h"

DialoginputPoints::DialoginputPoints(QWidget *parent) : //конструкутор
    QDialog(parent),
    ui(new Ui::DialoginputPoints)
{
    ui->setupUi(this);
    this->setWindowTitle("Ввод координат");
    ui->spinBox->setValue(3);
}

DialoginputPoints::~DialoginputPoints() //деструктор
{
    delete ui;
}

int *DialoginputPoints::getMas_x() const //геттер координат "х" точек вершин
{
    return mas_x;
}

int *DialoginputPoints::getMas_y() const //геттер координат "у" точек вершин
{
    return mas_y;
}

int DialoginputPoints::getPointsCount() const //геттер количества вершин
{
    return pointsCount;
}

void DialoginputPoints::setClosedCheck(bool newClosedCheck) //сеттер флага проверки закрытия
{
    ClosedCheck = newClosedCheck;
}

void DialoginputPoints::on_spinBox_valueChanged(int arg1) //изменяем значение строк в таблице
{
    ui->spinBox->setMinimum(3);
    ui->tableWidget->setRowCount(arg1);
    ui->tableWidget->setColumnCount(2);

    QStringList names;
    names.append("X");
    names.append("Y");
    ui->tableWidget->setHorizontalHeaderLabels(names);
}


void DialoginputPoints::on_pushButton_Ok_clicked() //подтверждаем введение координат
{
    int rows=ui->tableWidget->rowCount();

//    if (rows==0)
//    {
//        QMessageBox::warning(this, "", "Не введены координаты вершин");
//        return;
//    }

    if (mas_x!=nullptr)
    {
        delete [] mas_x;
    }

    if (mas_y!=nullptr)
    {
        delete [] mas_y;
    }

    mas_x=new int[rows];
    mas_y=new int[rows];

    pointsCount=rows;

    //флаги
    bool flag_isEmpty=false; //проверка, если ячейка пустая
    bool flag_isIncorrect=false; //проверка, если ячейка содержит некорректные данные
    bool flag_isBeyond=false; //проверка, если в ячейке хранится число, не входящее в область допустимых значений

    for (int i=0;i<rows;i++)
    {
        QTableWidgetItem *item_x=ui->tableWidget->item(i,0);
        QTableWidgetItem *item_y=ui->tableWidget->item(i,1);

        if (item_x==nullptr)
        {
            item_x=new QTableWidgetItem;
            ui->tableWidget->setItem(i,0,item_x);
            item_x->setBackground(Qt::red);
            flag_isEmpty=true;
        }
        else
        {
            item_x->setBackground(Qt::white);
        }

        if (item_y==nullptr)
        {
            item_y=new QTableWidgetItem;
            ui->tableWidget->setItem(i,1,item_y);
            item_y->setBackground(Qt::red);
            flag_isEmpty=true;
        }
        else
        {
            item_y->setBackground(Qt::white);
        }

        bool flag_x=false; //проверка считывания значений 'x' из ячеек
        bool flag_y=false; //проверка считывания значений 'y' из ячеек
        int x=item_x->text().toInt(&flag_x);
        int y=item_y->text().toInt(&flag_y);

        if (!flag_x)
        {
            item_x->setBackground(Qt::red);
            flag_isIncorrect=true;
        }
        else
        {
            item_x->setBackground(Qt::white);
        }

        if (!flag_y)
        {
            item_y->setBackground(Qt::red);
            flag_isIncorrect=true;
        }
        else
        {
            item_y->setBackground(Qt::white);
        }

        //Проверяем значение ячеек на вхождение в область допустимых значений
        if (x<-32000 || x>32000)
        {
            item_x->setBackground(Qt::red);
            flag_isBeyond=true;
        }
        else
        {
            item_x->setBackground(Qt::white);
        }

        if (y<-32000 || y>32000)
        {
            item_y->setBackground(Qt::red);
            flag_isBeyond=true;
        }
        else
        {
            item_y->setBackground(Qt::white);
        }

        //После окрашивания некорректной ячейки, заканчиваем итерацию цикла, если была найдена ошибка
        if (item_x==nullptr || item_y==nullptr)
        {
            continue;
        }
        if (!flag_x || !flag_y)
        {
            continue;
        }
        if (x<-32000 || x>32000 || y<-32000 || y>32000)
        {
            continue;
        }

        mas_x[i]=x;
        mas_y[i]=y;
    }

    //Выводим результат ошибочных данных в ячейках, если таковые(ошибки) присутствуют,
    //И, в таком случае, очищаем память
    if (flag_isEmpty)
    {
        QMessageBox::warning(this,"","Координаты вершин не заданы");
        delete [] mas_x;
        mas_x=nullptr;

        delete [] mas_y;
        mas_y=nullptr;
    }
    else if (flag_isIncorrect)
    {
        QMessageBox::warning(this,"","Координаты вершин содержат некорректные значения");
        delete [] mas_x;
        mas_x=nullptr;

        delete [] mas_y;
        mas_y=nullptr;
    }
    else if (flag_isBeyond)
    {
        QMessageBox::warning(this,"","Значения координат 'x' и 'y' должны быть в пределах от -32000 до 32000");
        delete [] mas_x;
        mas_x=nullptr;

        delete [] mas_y;
        mas_y=nullptr;
    }
    else
    {
        ClosedCheck=false;
        this->close();
    }
}


void DialoginputPoints::on_pushButton_cancel_clicked() //отменяем ввод координат
{
    this->close();
}

void DialoginputPoints::closeEvent(QCloseEvent *) //событие выхода
{
    this->close();
}


void DialoginputPoints::on_tableWidget_cellChanged(int row, int column) //проверка значений ячеек, введенных вручную
{
    bool flag;
    int val=ui->tableWidget->item(row,column)->text().toInt(&flag);
    if(flag)
    {
        if(val<-32000 || val>32000)
        {
            ui->tableWidget->item(row,column)->setBackground(Qt::red);
        }
        else
        {
            ui->tableWidget->item(row,column)->setBackground(Qt::white);
        }
    }
    else
    {
        ui->tableWidget->item(row,column)->setBackground(Qt::red);
    }
}

