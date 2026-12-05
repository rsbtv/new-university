#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <math.h>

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
    void on_radioButton_direct_clicked();

    void on_radioButton_inversive_clicked();

    void on_pushButton_solve_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
