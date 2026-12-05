#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : //конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("UDP_ChatRV");

    ui->label_IP_Show->hide();

    //установиливаем валидаторы натуральных чисел на значения портов
    QIntValidator *my_IntValidator=new QIntValidator(1,10000);
    ui->lineEdit_port->setValidator(my_IntValidator);
    ui->lineEdit_our_port->setValidator(my_IntValidator);

    //устанавливаем валидатор на ввод IP-адрес
    //создаем строку для регулярного выражения
    QString IP_Range = "(?:[0-1]?[0-9]?[0-9]|2[0-4][0-9]|25[0-5])";

    //создаем регулярное выражение с применением строки, как повторяющегося элемента
    QRegExp ipRegex ("^" + IP_Range + "\\." + IP_Range + "\\." + IP_Range + "\\." + IP_Range + "$");

    //создаем валидатор регулярного выражения с применением созданного регулярного выражения и устанавливаем его на lineEdit_adress
    QRegExpValidator *my_IP_Validator = new QRegExpValidator(ipRegex, this);
    ui->lineEdit_adress->setValidator(my_IP_Validator);

    gl_flagConnection=false;

    adress=nullptr;

    udpsocket=new QUdpSocket(this);
    connect(udpsocket,&QUdpSocket::readyRead,this,&MainWindow::read_data); //соединяем сигнал готовности данных с нашим слотом обработки

    timer=new QTimer(this); //создаем экземпляр класса
    connect(timer,SIGNAL(timeout()),this,SLOT(timer_tick()));
    counter=0; //инициализация счетчика
    timer->setInterval(1000);
    timer->setTimerType(Qt::PreciseTimer);

    ui->pushButton_stopSpam->setEnabled(false);

}

MainWindow::~MainWindow() //деструктор
{
    if (adress!=nullptr)
    {
        delete adress;
    }
    delete ui;
}

void MainWindow::read_data() //обработка поступивших данных
{
    char *data;
    int size;
    size=int(udpsocket->pendingDatagramSize()); //уточняем объем данных в очереди
    if (size>0)
    {
        data=new char [size+1];
        udpsocket->readDatagram(data,size); //читаем данные
        data[size]=0; //завершающий 0 - признак конца строки (так как передаем строки) Можно терминировать нулем при передаче (даже правильнее)
        QString stroka;
        stroka=QString::fromLocal8Bit(data,size);
        ui->textEdit_input->append(stroka);
        delete [] data;
    }
}


void MainWindow::timer_tick() //то, что будет запускаться по таймеру
{
    if (counter<ui->spinBox_spamTime->value())
    {
        counter++;
        char *data_spam;
        int size_spam;
        size_spam=ui->lineEdit_forSpamMessage->text().length();
        QByteArray ba_spam=ui->lineEdit_forSpamMessage->text().toLocal8Bit();
        data_spam=ba_spam.data();
        udpsocket->writeDatagram(data_spam,size_spam,*adress,quint16(port)); //отправка сообщения узлу с указанным адресом на указанный порт
        ui->textEdit_output->append(ui->lineEdit_forSpamMessage->text());
    }
    else
    {
        timer->stop();
        ui->pushButton_stopSpam->setEnabled(false);
        ui->spinBox_spamTime->setEnabled(true);
        counter=0;
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event) //отправка сообщений по нажатию на клавишу Enter
{
    if (event->key()==Qt::Key_Return)
    {
        on_pushButton_send_message_clicked();
    }
}

void MainWindow::on_pushButton_create_clicked() //создание соединения
{
    port=ui->lineEdit_port->text().toInt();
    if (port==0)
    {
        QMessageBox::information(this,"","Значение порта введено неверно");
        gl_flagConnection=false;
        return;
    }
    our_port=ui->lineEdit_our_port->text().toInt();
    if (our_port==0)
    {
        QMessageBox::information(this,"","Значение нашего порта введено неверно");
        gl_flagConnection=false;
        return;
    }
    udpsocket->abort();
    if (port!=0)
    {
        udpsocket=new QUdpSocket(this);
        udpsocket->bind(QHostAddress::Any,quint16(our_port)); //включаем привязку сокета к порту our_port и принимаем сообщения с любых адресов
        connect(udpsocket,&QUdpSocket::readyRead,this,&MainWindow::read_data); //соединяем сигнал готовности данных с нашим слотом обработки
        QString adress_name=ui->lineEdit_adress->text();

        int dot_counter=0;
        for (int i=0;i<adress_name.length()-1;i++)
        {
            if (adress_name[i]==".")
            {
                dot_counter+=1;
            }
        }

        if (dot_counter==3)
        {
            adress=new QHostAddress;
            adress->setAddress(adress_name);
            gl_flagConnection=true;
        }
        else
        {
            QMessageBox::information(this,"","IP-адрес введен неверно");
            return;
        }
    }
}

void MainWindow::on_pushButton_send_message_clicked() //отправка сообщений
{
    if (gl_flagConnection==true)
    {
        char *data;
        int size;
        size=ui->lineEdit_send_message->text().length();
        QByteArray ba=ui->lineEdit_send_message->text().toLocal8Bit();
        data=ba.data();
        udpsocket->writeDatagram(data,size,*adress,quint16(port)); //отправка сообщения узлу с указанным адресом на указанный порт
        ui->textEdit_output->append(ui->lineEdit_send_message->text());
        ui->lineEdit_send_message->clear();
    }
    else
    {
        QMessageBox::information(this,"","Соединение не установлено");
    }
}


void MainWindow::on_pushButton_IP_Show_clicked() //показываем IP-адрес
{
    QString localhostname=QHostInfo::localHostName(); //возвращаем имя хоста данного устройства
    QString localhostIP;
    QList<QHostAddress> hostList=QHostInfo::fromName(localhostname).addresses(); //находим IP-адреса, связанные с именем хоста
    foreach (const QHostAddress& address, hostList)
    {
        if (address.protocol()==QAbstractSocket::IPv4Protocol && address.isLoopback()==false) //находим нужный IPv4-адрес
        {
            localhostIP=address.toString();
        }
    }
    ui->label_IP_Show->show();
    ui->label_IP_Show->setText(localhostIP);

    //Суть константных ссылок заключается в том, что мы получаем доступ к значению переменной,
    //на которую сделана ссылка, но изменить ее не имеем права
}

void MainWindow::on_pushButton_spam_clicked() //начинаем спам по нажатию на кнопку
{
    if (gl_flagConnection==true)
    {
        timer->start();
        ui->pushButton_stopSpam->setEnabled(true);
        ui->spinBox_spamTime->setEnabled(false);
    }
    else
    {
        QMessageBox::information(this,"","Соединение не установлено");
    }
}


void MainWindow::on_pushButton_stopSpam_clicked() //кнопка остановки спама
{
    timer->stop();
    counter=0;
    ui->pushButton_stopSpam->setEnabled(false);
    ui->spinBox_spamTime->setEnabled(true);
}

