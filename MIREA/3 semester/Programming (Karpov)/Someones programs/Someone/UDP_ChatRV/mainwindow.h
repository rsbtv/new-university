#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtNetwork/QUdpSocket> //библиотека для работы с UDP
#include <QIntValidator>
#include <QRegularExpression>
#include <QRegExp>
#include <QMessageBox>
#include <QNetworkInterface>
#include <QHostInfo>
#include <QKeyEvent>
#include <QTimer>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void read_data(void); //слот для обработки поступивших данных

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void on_pushButton_create_clicked();

    void on_pushButton_send_message_clicked();

    void on_pushButton_IP_Show_clicked();

    void on_pushButton_spam_clicked();

    void on_pushButton_stopSpam_clicked();

    void timer_tick(void); //слот для обработки сигнала таймера

private:
    Ui::MainWindow *ui;
    QUdpSocket * udpsocket; //сам UDP сокет (указатель на него)
    QHostAddress * adress; //для адреса
    int port, our_port; //порты для связи

    bool gl_flagConnection; //глобальный флаг присутствия подключения

    QTimer *timer; //указатель на класс Таймер
    int counter; //счетчик

};

#endif // MAINWINDOW_H
