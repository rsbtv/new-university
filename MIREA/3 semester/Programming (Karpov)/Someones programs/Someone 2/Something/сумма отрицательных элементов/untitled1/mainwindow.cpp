#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->tableWidget->setRowCount(COUNT);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    summator mas;
    int *mas_items = mas.getMas_items();
    ui->tableWidget->setRowCount(COUNT);
    int k=0;
    for (int i=0;i<COUNT;i++)
    {
        mas_items[i]=rand()%200-100;

        QTableWidgetItem *ti=new QTableWidgetItem;
        ui->tableWidget->setItem(i,0,ti);
        QString val_str;
        val_str.setNum(mas_items[i]);
        ti->setText(val_str);
    }
    k=mas.sum();
    if (k==0)
    {
        ui->label->setText("В таблице нет отрицательных элементов");
    }
    else
    {
        ui->label->setText("Сумма отрицательных значений="+QString::number(k));
    }
}

void MainWindow::on_pushButton_2_clicked()
{
    summator mas;
    int *mas_items = mas.getMas_items();
    ui->tableWidget->setRowCount(COUNT);
    int k=0;
    for (int i=0;i<COUNT;i++)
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
        ui->label->setText("В таблице нет отрицательных элементов");
    }
    else
    {
        ui->label->setText("Сумма отрицательных значений="+QString::number(k));
    }
}
