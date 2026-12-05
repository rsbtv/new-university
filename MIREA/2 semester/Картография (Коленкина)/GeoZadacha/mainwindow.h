#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <math.h>
#include <QMessageBox>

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
    void on_radioButton_pryam_clicked();

    void on_radioButton_obr_clicked();

    void on_pushButton_res_clicked();

    void on_radioButton_pryamH_clicked();

    void on_radioButton_obrH_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
