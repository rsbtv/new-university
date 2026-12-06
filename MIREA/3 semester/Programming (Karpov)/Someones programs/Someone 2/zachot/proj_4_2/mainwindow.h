#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "my_class.h"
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
    void on_pushButton_addnew_clicked();

    void on_spinBox_valueChanged(int arg1);

    void on_pushButton_change_clicked();

    void on_pushButton_delete_clicked();

private:
    Ui::MainWindow *ui;

    my_class password_saver;
    int cur_max;

};

#endif // MAINWINDOW_H
