#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <summator.h>
#include <QTableWidgetItem>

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
    void on_pushButton_rand_clicked();

    void on_pushButton_sum_clicked();

    void on_spinBox_valueChanged(const QString &arg1);

    void on_tableWidget_itemChanged(QTableWidgetItem *item);

private:
    Ui::MainWindow *ui;
    //int *mas=nullptr;
};

#endif // MAINWINDOW_H
