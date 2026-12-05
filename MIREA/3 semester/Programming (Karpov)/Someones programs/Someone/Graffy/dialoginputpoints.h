#ifndef DIALOGINPUTPOINTS_H
#define DIALOGINPUTPOINTS_H

#include <QDialog>
#include <QMessageBox>
#include <QCloseEvent>
#include <QTableWidgetItem>

namespace Ui {
class DialoginputPoints;
}

class DialoginputPoints : public QDialog
{
    Q_OBJECT

public:
    explicit DialoginputPoints(QWidget *parent = nullptr);
    ~DialoginputPoints();

    int *getMas_x() const;

    int *getMas_y() const;

    int getPointsCount() const;

    void setClosedCheck(bool newClosedCheck);

private slots:
    void on_spinBox_valueChanged(int arg1);

    void on_pushButton_Ok_clicked();

    void on_pushButton_cancel_clicked();

    void closeEvent(QCloseEvent *event);

    void on_tableWidget_cellChanged(int row, int column);

private:
    Ui::DialoginputPoints *ui;

    int *mas_x=nullptr;
    int *mas_y=nullptr;
    int pointsCount=0;

    bool ClosedCheck=true;
};

#endif // DIALOGINPUTPOINTS_H
