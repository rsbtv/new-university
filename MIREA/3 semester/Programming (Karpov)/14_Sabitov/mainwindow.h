#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include "pixel.h"
#include "line.h"
#include "my_rect.h"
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
    //void on_pushButton_clicked();



    //void on_pushButton_Line_clicked();

    //void on_pushButton_Clear_clicked();

    //void on_pushButton_Rect_clicked();

    void on_pushButton_draw_clicked();

    void on_comboBox_figure_activated(int index);

    void on_comboBox_penStyle_activated(int index);

    void on_pushButton_clear_clicked();



    void on_horizontalSlider_valueChanged(int value);

    void on_pushButton_penColor_clicked();


    void on_pushButton_brushColor_clicked();

    void on_comboBox_brushStyle_activated(int index);

    void on_pushButton_clearParam_clicked();

    void on_lineEdit_X_textChanged();

    void on_lineEdit_Y_textChanged();

    void on_lineEdit_X_2_textChanged();

    void on_lineEdit_Y_2_textChanged();

    void on_lineEdit_lenghtAngle_textChanged();

private:
    Ui::MainWindow *ui;

    bool no_auto_change; // признак не авто ввода
    int row;
    int *arr;
    int size;

    QColor penColor;
    int r_pen, g_pen, b_pen, a_pen;
    QColor brushColor;
    int r_brush, g_brush, b_brush, a_brush;

    int mas_x[2];
    int mas_y[2];

    int mas_r1[2];
    int mas_r2[2];

    int mas_angle[2];
    int mas_lenghtAngle[2];
};

#endif // MAINWINDOW_H
