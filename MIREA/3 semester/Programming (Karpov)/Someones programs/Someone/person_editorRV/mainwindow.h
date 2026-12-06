#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>//подключаем библиотеку с окошками сообщений

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_clear_clicked();

    void on_pushButton_create_clicked();

    void on_lineEdit_name_textChanged(const QString &arg1);

    void on_lineEdit_str_textChanged(const QString &arg1);

    void calc_score(void);//расчет и проверка очков

    void on_lineEdit_dex_textChanged(const QString &arg1);

    void on_lineEdit_intel_textChanged(const QString &arg1);

    void on_lineEdit_luck_textChanged(const QString &arg1);

    void on_comboBox_race_currentIndexChanged(int index);

private:
    Ui::MainWindow *ui;
    int mas_str[4][2];//массив параметров силы 0,1,2,3 - расы (0 люди, 1 эльфы; 2 - мин(0) и макс(1)
    int mas_dex[4][2];//массив параметров ловкости
    int mas_intel[4][2];//массив параметров интеллекта
    int mas_luck[4][2];//массив параметров удачи
    QString classes[4][4][2];//массив классов
};

#endif // MAINWINDOW_H
