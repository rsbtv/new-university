#ifndef DIALOG_BRUSH_H
#define DIALOG_BRUSH_H

#include <QDialog>
#include "brush_style.h"

namespace Ui {
class Dialog_brush;
}

class Dialog_brush : public QDialog, public brush_style
{
    Q_OBJECT

public:
    explicit Dialog_brush(QWidget *parent = nullptr);
    ~Dialog_brush();
    void setStyleVisible (bool fl);
    void setValue(brush_style n_brush);
    int getValueStyle();
    int getValueRed();
    int getValueGreen();
    int getValueBlue();
    int getValueAlpha();
private slots:
    void on_sliderRed_b_valueChanged(int value);

    void on_sliderGreen_b_valueChanged(int value);

    void on_sliderBlue_b_valueChanged(int value);

    void on_sliderAlpha_b_valueChanged(int value);

    void on_buttonBox_accepted();

    void on_comboBox_penStyle_b_currentIndexChanged(int index);

private:
    Ui::Dialog_brush *ui;
    bool styleVisible;
};

#endif // DIALOG_BRUSH_H
