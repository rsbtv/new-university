#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include "pen.h"
namespace Ui {
class Dialog;
}

class Dialog : public QDialog, public pen
{
    Q_OBJECT

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog();
    void setStyleVisible (bool fl);
    void setValue(pen n_pen);
    void setWidthVisible(bool fl);
    void hideWidth();


private slots:
    void on_sliderRed_valueChanged(int value);

    void on_sliderGreen_valueChanged(int value);

    void on_sliderBlue_valueChanged(int value);

    void on_sliderAlpha_valueChanged(int value);

    void on_buttonBox_accepted();

    void on_sliderWidth_valueChanged(int value);

    void on_comboBox_penStyle_currentIndexChanged();

private:
    Ui::Dialog *ui;
    bool styleVisible;
    bool widthVisible;

};

#endif // DIALOG_H
