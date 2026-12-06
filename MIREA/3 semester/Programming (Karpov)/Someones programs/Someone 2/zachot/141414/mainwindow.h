#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include<polyline.h>
#include<dialog_m.h>
#include <QWidget>
#include <QObject>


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

//    void on_pushButton_clear_clicked();

    void on_pushButton_ris_clicked();

//    void my_slots (void);

//    void m_s(int &arg1);

//    void on_comboBox_stylepen_currentIndexChanged(int index);


private:
    int h=1000,w=1000;
    Ui::MainWindow *ui;
    int size;
    int *mas;
};
#endif // MAINWINDOW_H
