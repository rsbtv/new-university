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

    void on_pushButton_SetText_clicked();

    void on_pushButton_Writenum_clicked();

    void on_pushButton_SetNum_clicked();

//    void on_SetText_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
