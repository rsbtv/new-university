#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer> //подключили класс
#include <QMessageBox>
#include <QIntValidator>
#include <QValidator>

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
    void timer_tick(void); //слот для обработки сигнала таймера

    void down_timer_tick(void);

    void timer_regulator_tick(void);

    void on_pushButton_start_clicked();

    void on_pushButton_stop_clicked();

    void on_pushButton_pause_clicked();

    void on_pushButton_armagedon_clicked();

    void on_lineEdit_forSec_textChanged(const QString &arg1);

    void on_pushButton_begin_clicked();

private:
    Ui::MainWindow *ui;

    QTimer *timer; //указатель на класс Таймер
    int counter; //счетчик

    QTimer *down_timer; //указатель на класс Таймер
    int down_counter; //счетчик

    QTimer *regulator_timer; //указатель на класс Таймер
    int regulator_counter; //счетчик

};

#endif // MAINWINDOW_H
