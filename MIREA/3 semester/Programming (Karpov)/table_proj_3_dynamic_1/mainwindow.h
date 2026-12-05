#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QFileDialog>

#define MAX_MAS_SIZE 2000000 //максимальный размер массива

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

    void on_pushButton_random_clicked();

    void on_tableWidget_cellChanged(int row, int column);

    void on_pushButton_max_clicked();

    void on_pushButton_min_clicked();

    void on_pushButton_average_clicked();

    void on_pushButton_clear_clicked();

    void on_pushButton_sortBubble_clicked();

    void on_pushButton_sortGnome_clicked();

    void on_pushButton_sortBrush_clicked();

    void on_pushButton_sortMonkey_clicked();

    void on_pushButton_sortQuick_clicked();

    void quicksort(int first, int last);

    bool posled();

    void arrmix();

    void on_pushButton_search_clicked();

    void line_poisk(int search);

    void Bin_poisk(int search);

    void on_comboBox_search_highlighted(const QString &arg1);

    void on_pushButton_delete_clicked();

    void on_pushButton_zapolnit_clicked();

    void on_pushButton_saveTXT_clicked();

    void on_pushButton_saveBIN_clicked();

    void on_pushButton_openTXT_clicked();

    void on_pushButton_openBIN_2_clicked();

private:
    Ui::MainWindow *ui;
    bool no_auto_change; // признак НЕ автоматического ввода

    //int mas_table[MAX_MAS_SIZE]; //одномерный массив

    int * mas_table; //указатель на одномерный массив

    bool mas_changed;
    bool mas_exist;
    int size_int;

};

#endif // MAINWINDOW_H
