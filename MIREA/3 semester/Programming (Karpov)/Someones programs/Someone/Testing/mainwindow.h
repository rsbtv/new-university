#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void timer_tick(void); //слот для обработки сигнала таймера

    void down_timer_tick(void);

    void ta_handleButton(); //слот для обработки нажатия на кнопку повторного прохождения тестирования

    void on_pushButton_begin_clicked();

    void on_radioButton_question1_clicked();

    void on_radioButton_question2_clicked();

    void on_radioButton_question3_clicked();

    void on_radioButton_question4_clicked();

    void on_radioButton_question5_clicked();

    void on_pushButton_end_clicked();

    void on_radioButton_option1_clicked();

    void on_radioButton_option2_clicked();

    void on_radioButton_option3_clicked();

    void on_radioButton_option4_clicked();

private:
    Ui::MainWindow *ui;

    QTimer *timer; //указатель на класс Таймер
    int counter; //счетчик

    QTimer *down_timer; //указатель на класс Таймер
    int down_counter; //счетчик

    QTableWidget *tb_res=new QTableWidget(this);

    QLabel *label_res=new QLabel(this);

    QPushButton *test_again;

};
#endif // MAINWINDOW_H
