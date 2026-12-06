#ifndef OKNO_H
#define OKNO_H

#include <QDialog>
#include <QMessageBox>


namespace Ui {
class okno;
}

class okno : public QDialog
{
    Q_OBJECT

public:
    explicit okno(QWidget *parent = nullptr);
    ~okno();

    void getMas(int &siz, int *&mass);
    bool getfl(void);

private slots:
    void on_pushButton_close_clicked();

    void on_pushButton_clear_clicked();

    void on_pushButton_random_clicked();

    void on_spinBox_toch_valueChanged(const int &arg1);

    void on_pushButton_ris_clicked();

private:
    int size;
    bool no_auto_change;//признак НЕ авто. ввода
    Ui::okno *ui;

    int *mas;
    bool fl_;
};

#endif // OKNO_H
