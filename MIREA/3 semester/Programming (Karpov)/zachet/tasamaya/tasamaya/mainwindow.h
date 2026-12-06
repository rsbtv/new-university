#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox> // подкключаем библиотеку с окошками сообщений

#define MAX_MAS_SIZE 200//максимальный размер массива

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void quickSort(void);
private slots:

    void on_pushButton_AddSt_clicked();

    void on_pushButton_DelSt_clicked();

    void on_spinBox_Column_valueChanged(int arg1);

    void on_pushButton_Random_clicked();

    void on_tableWidget_cellChanged(int row, int column);

    void on_pushButton_Max_clicked();

    void on_pushButton_Min_clicked();

    void on_pushButton_Average_clicked();

    void on_pushButton_Puzir_clicked();

    void on_pushButton_Gnom_clicked();

    void on_pushButton_fast_clicked();

    void on_pushButton_Monkey_clicked();

    void on_pushButton_brush_clicked();

    void on_pushButton_vstavki_clicked();

    void on_pushButton_del_clicked();

    bool posled();

    void on_comboBox_search_highlighted(const QString &arg1);

    void Bin_poisk(int search);

    void line_poisk(int search);

    void on_pushButton_clicked();

    void on_pushButton_zapolnit_clicked();

    void on_comboBox_otv_currentIndexChanged(int index);

private:
    Ui::MainWindow *ui;
    bool no_auto_change; // Признак не автоматического режима
    int * mas_table;

};

#endif // MAINWINDOW_H
