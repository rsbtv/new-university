#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QTableWidgetItem>
#include <QMessageBox>

namespace Ui {
class Dialog;
}

class Dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog();

    void getMas(int &siz, int *&mass);//гет массива
    bool getfl(void);//гет флага для проверок

private slots:
    void on_pushButton_random_clicked();

    void on_pushButton_clear_clicked();

    void on_pushButton_close_clicked();

    void on_pushButton_ris_clicked();

    void on_spinBox_toch_valueChanged(int arg1);

    void on_tableWidget__itemChanged(QTableWidgetItem *item);

private:
    Ui::Dialog *ui;
    int size;
    bool no_auto_change;//признак НЕ авто. ввода
    int *mas=nullptr;
    bool fl_;
};

#endif // DIALOG_H
