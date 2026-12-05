#ifndef DIALOG_TABLE_H
#define DIALOG_TABLE_H

#include <QDialog>
#include <QMessageBox>

namespace Ui {
class dialog_table;
}

class dialog_table : public QDialog
{
    Q_OBJECT

public:
    explicit dialog_table(QWidget *parent = nullptr);
    ~dialog_table();

    void SetMas(int *p,int size);
    void GetMas(int *&p, int &size);
    bool GetExitFlag(void);

private slots:
    void on_spinBox_row_valueChanged(int arg1);

    void on_tableWidget_cellChanged(int row, int column);

    void on_pushButton_addRow_clicked();

    void on_pushButton_delRow_clicked();

    void on_pushButton_random_clicked();

    void on_pushButton_draw_clicked();

    void on_pushButton_cancel_clicked();

    void on_pushButton_clear_clicked();

private:
    Ui::dialog_table *ui;
    bool flag_exit;
    bool no_auto_change; // признак не авто ввода
    int * mas;
};

#endif // DIALOG_TABLE_H
