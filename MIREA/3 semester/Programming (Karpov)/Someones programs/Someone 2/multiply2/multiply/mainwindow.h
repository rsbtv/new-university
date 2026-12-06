#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <math.h> // для отслеживания переполнения
#include <map> // для поиска редчайщего эл.
#include <QDebug>
#include <finder.h>
#define MAX_MAS_SIZE 2000000 // макс значение строк тб.
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr); // конструктор
    ~MainWindow(); // деструктор

    bool checkTable(); // прототип функции

    void quickSort(int *array, int low, int high); // прототип функции

    int leastFrequent(int* arr, int n); // прототип функции

    double multiply(int*, int*, bool* = nullptr); // прототип функции

    int linearSearch(int arr[], int N, int x); // прототип функции


private slots:
    void on_spinBox_Row_valueChanged(int arg1); // прототип функции

    void on_pushButton_Random_clicked(); // прототип функции

    void on_pushButton_DoSome_clicked(); // прототип функции

    void on_tableWidget_cellChanged(int row, int column); // прототип функции

    void on_pushButton_Search_clicked();

    void on_pushButton_sort_clicked();

    void on_pushButton_Often_clicked();

private:
    Ui::MainWindow *ui;
    bool no_auto_change; // флаг
    int * arr; // указатель на тип int
};
#endif // MAINWINDOW_H
