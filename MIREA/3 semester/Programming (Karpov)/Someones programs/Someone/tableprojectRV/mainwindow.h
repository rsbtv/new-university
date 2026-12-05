#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QFileDialog>
#define MAX_MAS_SIZE 1000000//максимальный размер массива

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:


    void on_pushButton_addrow_clicked();

    void on_pushButton_delrow_clicked();

    void on_spinBox_row_valueChanged(int arg1);

    void on_pushButton_sum_clicked();

    void on_pushButton_random_clicked();

    void on_pushButton_max_clicked();

    void on_pushButton_min_clicked();

    void on_pushButton_ave_clicked();

    void clearMinAveMaxValues();

    void on_tableWidget_itemChanged(QTableWidgetItem *item);

    void on_pushButton_bubble_clicked();

    void on_pushButton_gnom_clicked();

    void QuickSortRec(int *mas, int size);//рекурсивная функция для реализации быстрой сортировки

    void on_pushButton_quick_clicked();

    void on_pushButton_brush_clicked();

    void on_pushButton_monkey_clicked();

    bool isSortmasCorrect();//проверка правильной последовательности элементов(обезьянья сортировка)

    void shuffle();//рандомная перестановка элементов массива(обезьянья сортировка)

    void on_pushButton_delduplicates_clicked();

    void on_pushButton_const_clicked();

    void on_pushButton_search_clicked();

    void on_pushButton_saveTXT_clicked();

    void on_pushButton_openTXT_clicked();

    void on_pushButton_saveBIN_clicked();

    void on_pushButton_openBIN_clicked();

private:
    Ui::MainWindow *ui;
    bool no_auto_change;//признак НЕ авто. ввода
    //int mas_table[MAX_MAS_SIZE];//в практике массив одномерный
    int *mas_table = nullptr;
    int size=0;//переменная, которая хранит размер массива
};

#endif // MAINWINDOW_H
