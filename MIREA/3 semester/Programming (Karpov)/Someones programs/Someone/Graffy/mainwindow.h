#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QColor>
#include <QColorDialog>
#include <QMessageBox>
#include <QWidget>
#include <my_widget.h>

#include <arch.h>
#include <circle.h>
#include <ellipse.h>
#include <line.h>
#include <pixel.h>
#include <rectangle.h>

#include <brokenline.h>
#include <polygon.h>

#include "dialoginputpoints.h"

#include <QDebug>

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
    void on_pushButton_draw_clicked();

    void on_pushButton_chosePenColor_clicked();

    void on_pushButton_choseBrushColor_clicked();

    void on_pushButton_entercoordinates_clicked();

    void on_comboBox_figures_currentTextChanged(const QString &arg1);

    void on_pushButton_clear_clicked();

    void on_comboBox_PenStyle_currentTextChanged(const QString &arg1);

    void on_comboBox_BrushStyle_currentTextChanged(const QString &arg1);

private:
    Ui::MainWindow *ui;

    QColor *colorPen=nullptr;
    QColor *colorBrush=nullptr;

    DialoginputPoints pointsDialog;

    int m_w=width();
    int m_h=height();
};
#endif // MAINWINDOW_H
