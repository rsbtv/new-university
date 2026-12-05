#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#define MAX_MAS_SIZE 50//максимальный размер массива

#include <QMainWindow>
#include <QTableWidgetItem>
#include <QMessageBox>
#include "table.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_tableWidget_itemChanged(QTableWidgetItem *item);

    void on_spinBox_rowCount_valueChanged(int rowCount);

    void on_pushButton_addRow_clicked();

    void on_pushButton_removeRow_clicked();

    void on_pushButton_clicked();

    void on_spinBox_valueChanged(int arg1);

private:
    Ui::MainWindow *ui;

    Table table;
    QString mas_table[MAX_MAS_SIZE];
    int str=0;
};
#endif // MAINWINDOW_H
