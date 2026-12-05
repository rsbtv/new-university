#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "my_thread.h" //подключили наш переопределенный класс потока
#include "ll_thread.h"
#include <QSemaphore>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    my_thread *thrd1; //указатель на поток 1
    my_thread *thrd2; //указатель на поток 2

    ll_thread *llt1;
    ll_thread *llt2;
    ll_thread *llt3;

    int counter_done=0;
    int counter_dead=0;
    int birthday_counter=0;


public slots:
    void potok_info(void); //слот для приема сигналов от потока ll_thread

private slots:
    void on_pushButton_run_clicked();

    void on_pushButton_ShowStat_clicked();

    void on_pushButton_ll_work_clicked();

    void on_pushButton_ll_kill_clicked();

    void on_spinBox_threadsCounter_valueChanged(int arg1);



private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
