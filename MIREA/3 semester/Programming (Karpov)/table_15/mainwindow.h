#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QFile>
#include <QMainWindow>
#include <QComboBox>
#include <QMessageBox>
#include "dialog_brush.h"
#include "dialog.h"
#include "brush_style.h"
#include "points_table.h"
#include "polyline.h"
#include <QPushButton>
#include "pixel.h"
#include "pen.h"
#include "line.h"
#include "polygon.h"
#include "rect.h"
#include "circle.h"
#include <QFileDialog>
#include "ellipse.h"
#include "arc.h"
#define FILE_NAME "save.dat"

#define KOL_COL 12
namespace Ui {
class MainWindow;
}
struct T_OBJ_DATA
{   pen my_pen;


    pen my_width;
    brush_style my_brush;
    int kol;
    int *mas;
    int kol1;
    int *mas1;
    color my_col;


};


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    T_OBJ_DATA * obj_data;
    int *arr;
    int size;


private slots:
    void on_spinBox_valueChanged(int arg1);

    void on_DrawButton_clicked();

    void on_ClearButton_clicked();

    void on_save_clicked();

    void on_load_clicked();

//    void on_tableWidget_cellChanged(int row, int column);
    void SetWhite();

private:
    Ui::MainWindow *ui;
    bool no_auto_change;
    bool ifLine;
    bool isPixel;
    bool isRect;
    bool isSphere;
    bool isEllipse;
    bool isArc;
    bool isPolyline;
    bool isPolygon;
protected slots:
    void cb_click(int arg1);
    void pb_click();
    void br_click();
    void lt_click();
};

#endif // MAINWINDOW_H
