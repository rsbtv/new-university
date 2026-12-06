#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow) // Конструктор
{
    ui->setupUi(this);

    TCPSocket = new QTcpSocket(this);
    TCPServer = new QTcpServer(this);

    spam_timer = new QTimer(this);
    connection_timer = new QTimer(this);

    mode = 0;
    clients = 0;
    first = true;
    connected_flag = false;
    stop_client = false;

    ui->pushButton_SendMes->hide();
    ui->pushButton_Disconnect->hide();
    ui->pushButton_ServerOff->hide();

    setWindowTitle("TCP Chat");
    ui->textEdit_Input->setReadOnly(true);

    ui->label->clear();
    ui->pushButton_Stop->hide();
    //    ui->lineEdit_Spam->hide();
    ui->pushButton_SPAM->setEnabled(false);
    ui->pushButton_SPAM->hide();
    //    ui->pushButton_Emoji_2->hide();

    connect(TCPSocket, SIGNAL(connected()),this, SLOT(connected()));
    connect(TCPSocket, SIGNAL(disconnected()), this, SLOT(disconnected()));
    connect(spam_timer, SIGNAL(timeout()), this, SLOT(spam()));
    connect(connection_timer, SIGNAL(timeout()), this, SLOT(connection_state()));
}

MainWindow::~MainWindow() // Деструктор
{
    on_pushButton_Stop_clicked();
    spam_timer->stop();
    if (mode == 1)
    {
        on_pushButton_ServerOff_clicked();
    }

    connection_timer->stop();

    TCPServer->close();
    //    TCPSocket->deleteLater();

    delete spam_timer;
    delete connection_timer;

    TCPSocket->abort();
    TCPSocket->disconnect();
    TCPSocket->disconnectFromHost();

    delete TCPSocket;
    delete TCPServer;

    TCPSocket = nullptr;
    TCPServer = nullptr;

    spam_timer = nullptr;
    connection_timer = nullptr;

    delete ui;

}

void MainWindow::read_data(void) // Поступили данные
{
    QByteArray ba;

    ba = TCPSocket->readAll();
    QString stroka(ba);

    if (!stroka.isEmpty())
        ui->textEdit_Input->append(stroka);
}

void MainWindow::new_connection(void) // Подключился клиент
{
    clients++;
    if (clients > 1)
    {
        // в отладчике он заходит в это условие и отрабатывает, но почему-то отключение не отработало верно
        QTcpSocket * clientSocket = new QTcpSocket(this);
        clientSocket = TCPServer->nextPendingConnection();
        clientSocket->disconnectFromHost();
        clientSocket->abort();


        delete clientSocket;
        clientSocket = nullptr;

        clients--;
    }
    else
    {
        TCPSocket = TCPServer->nextPendingConnection();

        disconnect(TCPServer, SIGNAL(newConnection()), this, SLOT(new_connection()));
        connect(TCPSocket, SIGNAL(readyRead()), this, SLOT(read_data()));
        ui->textEdit_Input->append("Client connected");
        connected_flag = true;

        connection_timer->start();
        ui->textEdit_Input->show();
        ui->lineEdit_SendMes->show();
        ui->pushButton_SendMes->show();
        //        ui->lineEdit_Spam->show();
        ui->pushButton_SPAM->show();
        ui->pushButton_Emoji_2->show();
        ui->pushButton_SPAM->setEnabled(true);
        connect(TCPServer, SIGNAL(newConnection()), this, SLOT(new_connection()));
    }
}

void MainWindow::disconnected(void) // клиент отключился
{
    TCPSocket->write("Client disconnected");
    TCPSocket->abort();
    ui->textEdit_Input->append("Client disconnected");

    ui->pushButton_Disconnect->hide();
    ui->pushButton_Settings->setEnabled(true);
    ui->pushButton_SendMes->hide();

    on_pushButton_Stop_clicked();
    //    ui->lineEdit_Spam->hide();
    ui->pushButton_SPAM->hide();
    ui->pushButton_Stop->hide();
    //    ui->pushButton_Emoji_2->hide();
    ui->label->clear();

    connected_flag = false;

    clients--;
}

void MainWindow::connected(void) // Слот подключения
{
    connected_flag = true;
    stop_client = true;
}

void MainWindow::on_pushButton_SendMes_clicked() // Отправка сообщения
{
    QByteArray ba;

    ba.append(nick + ": " + ui->lineEdit_SendMes->text().toUtf8());

    TCPSocket->write(ba);

    ui->textEdit_Input->append(ba);
}

// 1) Проверки - done
// 2) Русский язык - done
// 3) Вывод своего IP - done
// 4) Добавить код на обрыв соединения - done
// 5) Добавить защиту от повторного подключения - done
// 6) СПАМ - done
// 7) Бонусная задача: добавить фильтр выражений, добавить передачу картинок, файлов

void MainWindow::on_pushButton_Settings_clicked() // Нажата кнопка настроек
{
    Dialog_settings dialog;
    if (!first)
    {
        dialog.printNick(nick);
        dialog.printPort(port);
        dialog.printAdress(string_adress);
    }
    dialog.exec();

    if (dialog.mode == 2) // Клиент подключается к серверу
    {
        nick = dialog.getNick();
        port = dialog.getPort();
        string_adress = dialog.getAdress();
        QHostAddress * adress;
        adress = new QHostAddress;
        adress->setAddress(string_adress);

        TCPSocket->connectToHost(*adress, quint16(port));

        if (TCPSocket->waitForConnected(1000))
        {
            connect(TCPSocket, SIGNAL(readyRead()), this, SLOT(read_data()));

            ui->pushButton_SendMes->setVisible(true);

            first = false;
            connected_flag = true;

            ui->label->setText("Клиент");

            ui->lineEdit_SendMes->show();
            ui->pushButton_SendMes->show();
            ui->pushButton_SPAM->show();
            //            ui->lineEdit_Spam->show();
            //            ui->pushButton_Emoji_2->show();
            ui->pushButton_SPAM->setEnabled(true);
            mode = 2;

            ui->pushButton_Disconnect->show();
            ui->pushButton_Settings->setEnabled(false);

            if (ui->lineEdit_SendMes->text().isEmpty())
                ui->pushButton_SendMes->setEnabled(false);
            else
                ui->pushButton_SendMes->setEnabled(true);

            if (ui->lineEdit_Spam->text().isEmpty())
                ui->pushButton_SPAM->setEnabled(false);
            else
                ui->pushButton_SPAM->setEnabled(true);
        }
        else
        {
            TCPSocket->abort();
            on_pushButton_Disconnect_clicked();
            QMessageBox::information(this, "Ошибка", "Данный сервер занят или не существует", QMessageBox::Ok);
        }
    }

    else if (dialog.mode == 1) // Создан сервер
    {
        clients = 0;
        mode = 1;
        nick = dialog.getNick();
        port = dialog.getPort();
        ui->pushButton_Disconnect->hide();
        ui->pushButton_ServerOff->show();

        TCPServer->listen(QHostAddress::Any, quint16(port));
        if (TCPServer->isListening())
        {
            connect(TCPServer, SIGNAL(newConnection()), this, SLOT(new_connection()));

            first = false;
            stop_client = false;

            ui->label->setText("Сервер");
            ui->pushButton_Settings->setEnabled(false);
        }
        else {
            QMessageBox::information(this, "Ошибка", "Данный сервер занят", QMessageBox::Ok);
            on_pushButton_ServerOff_clicked();
        }
    }
}

void MainWindow::on_pushButton_Emoji_clicked() // Нажата кнопка эмоджи
{
    Dialog_emoji dialog;
    connect(&dialog, SIGNAL(newEmoji(QString)), this, SLOT(printEmojis(QString)));
    dialog.exec();
}

void MainWindow::printEmojis(QString new_emoji) // вывод эмоджи в лайн эдит
{
    ui->lineEdit_SendMes->setText(ui->lineEdit_SendMes->text() + new_emoji);
}

void MainWindow::on_pushButton_Disconnect_clicked() // Нажата кнопка отключиться от сервера
{
    ui->pushButton_Disconnect->hide();
    ui->pushButton_Settings->setEnabled(true);
    ui->pushButton_SendMes->hide();
    ui->pushButton_SPAM->hide();
    ui->pushButton_Stop->hide();

    TCPSocket->disconnectFromHost();
    TCPSocket->abort();

    ui->label->clear();
    mode = 1;

    on_pushButton_Stop_clicked();
    ui->pushButton_SPAM->hide();
}

void MainWindow::on_pushButton_ServerOff_clicked() // Нажата кнопка отключить сервер
{
    connected_flag = false;
    ui->pushButton_ServerOff->hide();
    ui->pushButton_Settings->setEnabled(true);
    ui->pushButton_SendMes->hide();

    ui->pushButton_SPAM->hide();
    ui->pushButton_Stop->hide();

    TCPSocket->write("Server off");
    ui->textEdit_Input->append("Server off");

    TCPSocket->abort();
    TCPSocket->disconnectFromHost();
    TCPSocket->disconnect();
    TCPServer->close();
    ui->label->clear();

    clients = 0;
    mode = 0;
    stop_client = false;

    on_pushButton_Stop_clicked();
    ui->pushButton_SPAM->hide();
}


void MainWindow::on_pushButton_SPAM_clicked() // Нажата кнопка СПАМ
{
    QString message = nick + ":" + ui->lineEdit_Spam->text();
    spam_ba = message.toUtf8();
    spam_timer->start(150);

    ui->pushButton_SPAM->hide();
    ui->pushButton_Stop->show();
    ui->lineEdit_Spam->setEnabled(false);
    ui->pushButton_Emoji_2->setEnabled(false);
}

void MainWindow::spam() // функция отпарвки спама
{
    if (spam_ba.size() != nick.size() + 1)
    {
        TCPSocket->write(spam_ba);
        ui->textEdit_Input->append(spam_ba);
    }
}

void MainWindow::on_pushButton_Stop_clicked() // нажата кнопка стоп
{
    spam_timer->stop();

    ui->lineEdit_Spam->setEnabled(true);
    ui->pushButton_Emoji_2->setEnabled(true);
    ui->pushButton_SPAM->show();
    ui->pushButton_Stop->hide();
}

void MainWindow::connection_state(void) // проверка подключения
{
    if (mode == 1)
    {
        if (clients == 0)
        {
            ui->pushButton_SendMes->hide();
            //            ui->lineEdit_Spam->hide();
            on_pushButton_Stop_clicked();
            //            ui->pushButton_Emoji_2->hide();
            ui->pushButton_SPAM->hide();
            stop_client = false;
        }
    }
    if (TCPSocket->state() == QAbstractSocket::UnconnectedState)
    {
        if (mode == 1)
        {
            clients = 0;
            stop_client = false;
        }
        if (mode == 2)
        {
            on_pushButton_Disconnect_clicked();
            QMessageBox::information(this, "Ошибка", "Данный сервер занят или не существует", QMessageBox::Ok);
        }
        if (connected_flag)
        {
            clients = 0;
        }
        connected_flag = false;
    }
}

void MainWindow::on_lineEdit_SendMes_textChanged() // Изменен лайнЭдит отправки сообщения
{
    if (ui->lineEdit_SendMes->text().isEmpty())
    {
        ui->pushButton_SendMes->setEnabled(false);
    }
    else {
        ui->pushButton_SendMes->setEnabled(true);
    }
}

void MainWindow::on_lineEdit_Spam_textChanged() // Изменен лайн эдит спама
{
    if (ui->lineEdit_Spam->text().isEmpty())
    {
        ui->pushButton_SPAM->setEnabled(false);
    }
    else {
        ui->pushButton_SPAM->setEnabled(true);
    }
}

void MainWindow::on_pushButton_Emoji_2_clicked() // Нажата кнопка эмоджи для спама
{
    Dialog_emoji dialog;
    connect(&dialog, SIGNAL(newEmoji(QString)), this, SLOT(printEmojisSpam(QString)));
    dialog.exec();
}

void MainWindow::printEmojisSpam(QString new_emoji) // вывод эмоджи
{
    ui->lineEdit_Spam->setText(ui->lineEdit_Spam->text() + new_emoji);
}
