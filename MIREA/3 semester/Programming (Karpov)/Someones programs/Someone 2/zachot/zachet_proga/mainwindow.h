#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>

#include "my_class.h"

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
    void on_pushButton_clicked(); //нажата кнопка проверки

    void on_lineEdit_str1_textChanged(const QString &arg1); //изменили строку 1

    void on_lineEdit_str2_textChanged(const QString &arg1); //изменили строку 2

    void on_lineEdit_str1_returnPressed(); //нажали Enter

    void on_lineEdit_str2_returnPressed(); //нажали Enter

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
