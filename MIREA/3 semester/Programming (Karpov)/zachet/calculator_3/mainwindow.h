#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <math.h>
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
    void on_radioButton_Sum_clicked();

    void on_radioButton_Sub_clicked();

    void on_radioButton_Mul_clicked();

    void on_radioButton_Div_clicked();

    void on_pushButton_clicked();

    void on_radioButton_Sqrt_clicked();

    void on_radioButton_Sin_clicked();

    void on_radioButton_Cos_clicked();

    void on_radioButton_ASin_clicked();

    void on_radioButton_ACos_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
