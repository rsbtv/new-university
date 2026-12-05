#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter> // включение рисования
#include <QRandomGenerator> // вкл. рандома
#include <QMessageBox> // вкл. информационного окна
#include <my_widget.h>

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

    void on_pushButton_Draw_Im_clicked();

    void on_action_Clear_triggered();

protected:


private:
    Ui::MainWindow *ui;
    bool fl_draw;
};

#endif // MAINWINDOW_H
