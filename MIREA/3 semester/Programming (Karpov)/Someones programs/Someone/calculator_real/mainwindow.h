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
    void on_radioButton_SUM_clicked();

    void on_pushButton_clicked();


    void on_radioButton_SUB_clicked();

    void on_radioButton_MUL_clicked();

    void on_radioButton_DIV_clicked();

    void on_radioButton_SQR_clicked();

    void on_radioButton_SINUS_clicked();

    void on_radioButton_COSINUS_clicked();

    void on_radioButton_ARCSINUS_clicked();

    void on_radioButton_ARCCOSINUS_clicked();

    void on_radioButton_dgg_clicked();

    void on_radioButton_rgg_clicked();

    void on_radioButton_dgg_ter_clicked();

    void on_radioButton_math_clicked();

    void on_radioButton_geo_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
