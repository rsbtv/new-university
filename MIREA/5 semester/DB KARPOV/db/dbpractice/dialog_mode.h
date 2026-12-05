#ifndef DIALOG_MODE_H
#define DIALOG_MODE_H

#include <QDialog>
#include <QMessageBox>

namespace Ui {
class Dialog_mode;
}

class Dialog_mode : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_mode(QWidget *parent = nullptr);
    ~Dialog_mode();

    bool getBool();

private slots:
    void on_pushButton_Enter_clicked();

    void setBool(bool enter);



private:
    Ui::Dialog_mode *ui;

    bool admin = false;
};

#endif // DIALOG_MODE_H
