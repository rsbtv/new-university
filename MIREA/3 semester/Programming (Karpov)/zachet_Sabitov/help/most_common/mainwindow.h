#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>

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
    void on_pushButton_clicked();

    void quicksort(int first, int last);

    void on_spinBox_valueChanged(int arg1);

    void on_pushButton_rand_clicked();

    void on_tableWidget_cellChanged(int row);

private:
    Ui::MainWindow *ui;

    int * mas_table;

};

#endif // MAINWINDOW_H
