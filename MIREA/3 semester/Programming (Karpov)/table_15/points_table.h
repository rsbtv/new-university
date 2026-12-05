#ifndef POINTS_TABLE_H
#define POINTS_TABLE_H

#include <QDialog>
#include <QMessageBox>

namespace Ui {
class points_table;
}

class points_table : public QDialog
{
    Q_OBJECT

public:
    explicit points_table(QWidget *parent = nullptr);
    ~points_table();
    bool SetValue(int kol, int*mas);
    bool GetValue(int &kol, int *&mas);
    bool isR();

private slots:
    void on_spinBox_valueChanged(int arg1);


    void on_Cancel_button_clicked();

    void on_OK_button_clicked();

    void on_tableWidget_cellChanged(int row, int column);

    void on_pushButton_rdm_clicked();

    void on_pushButton_del_clicked();

    void on_pushButton_add_clicked();

private:
    Ui::points_table *ui;
    bool isOk;
    bool isReady;
    bool fl_null;
    bool no_auto_change;
    int*mas;
};

#endif // POINTS_TABLE_H
