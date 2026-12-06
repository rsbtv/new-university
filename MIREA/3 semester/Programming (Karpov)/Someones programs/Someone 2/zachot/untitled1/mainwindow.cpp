#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->spinBox->setValue(1);

    //COUNT = ui->spinBox->value();

    ui->tableWidget->setRowCount(ui->spinBox->value());
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_rand_clicked()
{
    summator kol;
    ui->tableWidget->setRowCount(ui->spinBox->value());
    int count=ui->spinBox->value();
    kol.setKol(count);
    //int b=kol.getKol();
    int val;

    for (int i=0;i<count;i++)
    {
        val=rand()%200-100;

        QTableWidgetItem *ti=new QTableWidgetItem;
        ui->tableWidget->setItem(i,0,ti);
        ui->tableWidget->item(i,0)->setText(QString::number(val));
    }

}

void MainWindow::on_pushButton_sum_clicked()
{
    summator mas;
    summator kol;
    int count=ui->spinBox->value();
    kol.setKol(count);
    int b=kol.getKol();
    int *mas_items = mas.getMas_items();
    ui->tableWidget->setRowCount(ui->spinBox->value());
    int k=0;
    for (int i=0;i<b;i++)
    {

        QTableWidgetItem *ti = ui->tableWidget->item(i, 0);
        if (ti==nullptr)
        {
            ui->label->setText("Таблица содержит пустые ячейки");
            return;
        }

        QString val_str = ti->text();
        bool flag = false;
        mas_items[i] = val_str.toInt(&flag);
        if(!flag)
        {
            ui->label->setText("Таблица содержит неекорректные ячейки");
            return;
        }
    }
    k=mas.sum();

    if (k==0)
    {
        ui->label->setText("В таблице нет четных элементов");
    }
    else
    {
        ui->label->setText("Сумма четных значений="+QString::number(k));
    }
    delete [] mas_items;
    //mas_items= nullptr;
}

void MainWindow::on_spinBox_valueChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    ui->tableWidget->setRowCount(ui->spinBox->value());
}

void MainWindow::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    Q_UNUSED(item);
    ui->label->setText("Сумма четных значений = ");
}
