#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter> // включение рисования
#include <QRandomGenerator> // вкл. рандома
#include <QMessageBox> // вкл. информационного окна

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

    void on_pushButton_draw_clicked();

    void on_pushButton_clear_clicked();

    void on_spinBox_x_valueChanged(int arg1);

    void on_spinBox_y_valueChanged(int arg1);

    void on_spinBox_kmin_valueChanged(int arg1);

    void on_spinBox_k_max_valueChanged(int arg1);

    void on_radioButton_clicked();

    void on_radioButton_2_clicked();

protected:
    void paintEvent(QPaintEvent *);

private:
    Ui::MainWindow *ui;
    bool fl_draw;
    int x=0,y=0,k=1;
};

#endif // MAINWINDOW_H
