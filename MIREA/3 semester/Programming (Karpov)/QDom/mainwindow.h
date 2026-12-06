#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include <QColor>
#include <QMessageBox>
#include <QtMath>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *); //переопределяем событие обновления изображения

private slots:


    void on_pushButton_risyem_clicked();

    void on_pushButton_zvezd_clicked();

private:
    Ui::MainWindow *ui;
    bool cl = false;
    bool zvezd = false;
};

#endif // MAINWINDOW_H
