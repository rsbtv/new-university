#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlTableModel>
#include <QtSql/QSqlRelationalTableModel>
#include <QtSql/QSqlRelationalDelegate>
#include <QMessageBox>
#include <QDebug>
#include <dialog_mode.h>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_pushButton_Submit_clicked();

    void on_pushButton_Revert_clicked();

    void on_comboBox_currentIndexChanged();

    void on_pushButton_Add_clicked();

    void on_pushButton_Del_clicked();

    void on_horizontalSlider_valueChanged(int value);

    void on_pushButton_clicked();

    void on_pushButton_Search_clicked();

    void on_pushButton_Reset_clicked();

    void on_pushButton_Enter_clicked();

    void on_pushButton_Exit_clicked();

private:
    Ui::MainWindow *ui;
    QSqlDatabase *db;
    QSqlQuery qw;
    QSqlRelationalTableModel *model;
    bool admin = false;
};
#endif // MAINWINDOW_H
