#ifndef DIALOG_M_H
#define DIALOG_M_H

#include <QDialog>
#include <QMessageBox>
#include <QTableWidgetItem>

namespace Ui {
class Dialog_m;
}

class Dialog_m : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_m(QWidget *parent = nullptr);
    ~Dialog_m();

    void getMas(int &siz, int *&mass);//гет массива
    bool getfl(void);//гет флага для проверок

private slots:
    void on_spinBox_toch_valueChanged(int arg1);

    void on_pushButton_random_clicked();

    void on_pushButton_clear_clicked();

    void on_pushButton_close_clicked();

    void on_pushButton_ris_clicked();

    void on_tableWidget__itemChanged(QTableWidgetItem *item);

private:
    Ui::Dialog_m *ui;

    int size;
    bool no_auto_change;//признак НЕ авто. ввода
    int *mas=nullptr;
    bool fl_;
};

#endif // DIALOG_M_H
