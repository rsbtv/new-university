#include "points_table.h"
#include "ui_points_table.h"

points_table::points_table(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::points_table)
{
    ui->setupUi(this);
    isOk=false;
    int val=ui->spinBox->value();
    ui->tableWidget->setRowCount(val);
}

points_table::~points_table()
{
    delete ui;
}

bool points_table::SetValue(int kol, int *mas)
{
    isOk=false;
    if ((kol<3||kol>20))
        return (false);
    ui->spinBox->setValue(kol);

    if (mas!=nullptr)

    {
        int i=0;
        int mas_size=kol*2;

        for (int j=0; j<kol;j++)
        {
            if (ui->tableWidget->item(j,0)==nullptr)
            {
                QTableWidgetItem *ti = new QTableWidgetItem;
                ui->tableWidget->setItem(j,0,ti);

            }
            ui->tableWidget->item(j,0)->setText(QString::number(mas[i]));
            i++;

            if (ui->tableWidget->item(j,1)==nullptr)
            {
                QTableWidgetItem *ti = new QTableWidgetItem;
                ui->tableWidget->setItem(j,1,ti);

            }
            ui->tableWidget->item(j,1)->setText(QString::number(mas[i]));
            i++;
        }

    }
    return(true);
}
bool points_table::GetValue(int &kol, int *&mas)
{
    if(!isOk)
        return(false);
    kol=ui->spinBox->value();

    if (mas!=nullptr)
        delete [] mas;

    mas = new int[kol+kol];
    int i=0;

    for (int j=0; j<kol;j++)
    {
        if (ui->tableWidget->item(j,0)==nullptr)
        {
            mas[i]=0;

        }
        else
            mas[i]=ui->tableWidget->item(j,0)->text().toInt();
        i++;

        if (ui->tableWidget->item(j,1)==nullptr)
        {
            mas[i]=0;

        }
        else
            mas[i]=ui->tableWidget->item(j,1)->text().toInt();
        i++;

    }

    return(true);



}

bool points_table::isR()
{if (isReady)
    {return true;
    }
    else
    {
        return false;
    }

}

void points_table::on_spinBox_valueChanged(int arg1)
{
    ui->tableWidget->setRowCount(arg1);

}



void points_table::on_Cancel_button_clicked()
{
    isOk=false;
    close();
}

void points_table::on_OK_button_clicked()
{   int kol=ui->spinBox->value();
    bool fl_notOk = false;
    bool flag;
    //проверка значений таблицы
    for (int j=0; j<kol;j++)
    {
        if (ui->tableWidget->item(j,0)==nullptr)
        {
            QTableWidgetItem * ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(j,0,ti);
            ui->tableWidget->item(j, 0)->setBackground(Qt::red);
            fl_null=true;
        }




        if (ui->tableWidget->item(j,1)==nullptr)
        {
            QTableWidgetItem * ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(j,1,ti);
            ui->tableWidget->item(j, 1)->setBackground(Qt::red);
            fl_null=true;
        }

        int x = ui->tableWidget->item(j, 0)->text().toInt(&flag);
        if (!flag||x<0)
        {
            fl_notOk=true;
            ui->tableWidget->item(j, 0)->setBackground(Qt::red);
//
        }
        int y = ui->tableWidget->item(j, 1)->text().toInt(&flag);
        if (!flag||y<0)
        {
            fl_notOk=true;
            ui->tableWidget->item(j, 1)->setBackground(Qt::red);
//

        }







    }
    if (!fl_notOk)
        //если все хорошо, то
    {
        isOk=true;
        isReady=true;

        close();

    }
    else {
        QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");

    }
    //иначе сообщения, подсветка красным и тп
}

void points_table::on_tableWidget_cellChanged(int i, int column)
{

        bool flag;
        int val=ui->spinBox->value();
        for (i=0;i<val;i++)
        { if(ui->tableWidget->item(i,0)==nullptr)
            {
                QTableWidgetItem*ti=new QTableWidgetItem;
                ui->tableWidget->setItem(i,0,ti);
            }
        int x = ui->tableWidget->item(i, 0)->text().toInt(&flag);

        if (flag && x>=0) // если значение в клетке конвертировалось в Int
            ui->tableWidget->item(i, 0)->setBackground(Qt::white);
        else // если значение в клетке не конвертировалось в Int
            ui->tableWidget->item(i, 0)->setBackground(Qt::red);
        if(ui->tableWidget->item(i,1)==nullptr)
                    {
                        QTableWidgetItem*ti=new QTableWidgetItem;
                        ui->tableWidget->setItem(i,1,ti);
                    }
        int y = ui->tableWidget->item(i, 1)->text().toInt(&flag);

        if (flag && y>=0) // если значение в клетке конвертировалось в Int
            ui->tableWidget->item(i, 1)->setBackground(Qt::white);
        else // если значение в клетке не конвертировалось в Int
            ui->tableWidget->item(i, 1)->setBackground(Qt::red);

    }
}

void points_table::on_pushButton_rdm_clicked()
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
        val = rand()%1000+1;
        ui->tableWidget->item(i, 0)->setBackground(Qt::white);
        ui->tableWidget->item(i, 0)->setText(QString::number(val));
        val = rand()%450+1;
        ui->tableWidget->item(i, 1)->setBackground(Qt::white);
        ui->tableWidget->item(i, 1)->setText(QString::number(val));
    }
    no_auto_change = true;
}

void points_table::on_pushButton_del_clicked()
{
    ui->spinBox->setValue(ui->spinBox->value()+1);
}

void points_table::on_pushButton_add_clicked()
{
    ui->spinBox->setValue(ui->spinBox->value()-1);
}
