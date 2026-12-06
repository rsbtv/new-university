#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#define PACKET 64000

#include <QMainWindow>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>
#include <QtNetwork/QNetworkInterface> //Для поиска локального адреса ПК
#include <QValidator> //Для валидации полей для ввода
#include <QColor> //Для цвета
#include <QPalette> //Для цвета
#include <QRegularExpression> //Для валидации полей для ввода
#include <QMessageBox> //Для вызова модульного окна
#include <QHostInfo> //для поиска айпи
#include <QTimer> //для спама
#include <QKeyEvent> //для закрытия
#include <QTime>//для вывода времени
#include <QIODevice>//для работы с файлами
#include <QFileDialog>//для выбора пути сохранения файла
#include <QFile>//для работы с файлами
#include <QShortcut>

#pragma once
#include <QDataStream>//для передачи файлов
#include <QIODevice>//для работы с файлами
#include <QDesktopServices>


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);//конструктор
    ~MainWindow();//деструктор

    void keyPressEvent(QKeyEvent* e); //переопределение события нажатия кнопки

    void SendMessage(int command, QString mes);//функция отправки сообщения

    void SendMessage(int command);//перегрузка функции отправки сообщения

    void SendFile(QFile file_to_send);//отправка файла

private slots:

    void fromClientDisconnection();//Отключение сервера от клиента

    void fromServerDisconnection();//Отключение клиента от сервера

    void read_data(void); //чтение полученной инфы

    void new_connection(void); //новое подключение

    void on_pushButton_Create_clicked(); //Создать сервер

    void on_pushButton_Connect_clicked(); //подключиться к серверу

    void on_pushButton_SendMes_clicked();//отправить сообщение

    void on_lineEdit_Port_textChanged(const QString &arg1);//обработка поля порта

    void on_lineEdit_Adress_textChanged(const QString &arg1);//обработка поля адреса

    void on_pushButton_Disconnect_clicked(); //отключиться от сервера

    void on_pushButton_ShowAddress_clicked();//показать адресс

    void on_radioButton_Client_clicked();//режим клиента

    void on_radioButton_Server_clicked();//режим сервера

    void on_pushButton_SPAM_clicked();//Спам кнопка

    void timer_tik();//обработчик таймера

    void on_lineEdit_SPAM_textChanged(const QString);//обработчик текста спам сообщения

    void on_lineEdit_Mes_textChanged(const QString);//обработчик текста сообщения

    void on_pushButton_Path_clicked();//указываем путь

    void on_pushButton_Send_File_clicked();//отправляем файл

    void on_pushButton_Downloads_clicked();//открываем папку с загрузками


private:
    Ui::MainWindow *ui;
    QTcpServer *TCPServer;// указатель на сервер
    QTcpSocket *TCPSocket;// указатель на сокет
    QHostAddress * adress; //для адреса
    QRegularExpressionValidator* ipVal; //валидация ipv4
    QRegularExpressionValidator* portVal; //валидация портов
    QTimer* timer;//Указатель на таймер
    QString name;//имя пользователя
    QString currentFileName;
    QByteArray finalData;
    quint16 nextBlockSize;//размер блока для чтения
    qint64 tmpBlock;
    qint64 size_of_incoming_file;
    QString filePath;//путь
    bool isGoodAdress; //Признак правильного адреса
    bool isGoodConnection; //Признак создания соединения
    int counter;//счетчик таймера
    bool isSpamming;//ЧТО СЕЙЧАС ПРОИСХОДИТ?!
    bool isconnected;//признак соединенности
    int interval;//для задания интервала отправки СПАМ смски
    qint64 dataCame;
    QShortcut* sCut;

    void sCutSlot();

    QFile* file;

};

#endif // MAINWINDOW_H
