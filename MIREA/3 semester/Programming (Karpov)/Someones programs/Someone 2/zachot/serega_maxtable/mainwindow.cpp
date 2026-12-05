#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    //int row=item->row();//на какой строке находится элемент
    //mas_table[row]= item->text();//вносим элемент в массив
}


void MainWindow::on_spinBox_rowCount_valueChanged(int rowCount)
{
    table.resize(rowCount);
    ui->tableWidget->setRowCount(rowCount);
    ui->spinBox->setMaximum(rowCount);
}


void MainWindow::on_pushButton_addRow_clicked()
{
    ui->spinBox_rowCount->setValue(ui->spinBox_rowCount->value() + 1);
    ui->spinBox->setMaximum(ui->spinBox_rowCount->value());
}


void MainWindow::on_pushButton_removeRow_clicked()
{
    ui->spinBox_rowCount->setValue(ui->spinBox_rowCount->value() - 1);
    ui->spinBox->setMaximum(ui->spinBox_rowCount->value());
}


void MainWindow::on_pushButton_clicked()
{
    if (str==0)
    {
        QMessageBox::warning(this,"","");
        return;
    }
    if (ui->tableWidget->item(str-1,0)!=nullptr)
    {
        ui->tableWidget->scrollToItem(ui->tableWidget->item(str-1,0));
        ui->tableWidget->item(str-1,0)->setBackground(Qt::green);
    }
}

void MainWindow::on_spinBox_valueChanged(int arg1)
{
    str=arg1;
}
