#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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

    void on_pushButton_fak_clicked();

    void on_pushButton_fak_rek_clicked();

    int fak(int fak1);

private:
    Ui::MainWindow *ui;

    QString * mas; //указатель на одномерный массив
};

#endif // MAINWINDOW_H
