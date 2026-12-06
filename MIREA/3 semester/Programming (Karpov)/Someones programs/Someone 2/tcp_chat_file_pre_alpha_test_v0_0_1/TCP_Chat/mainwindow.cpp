#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) ://конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("TCP чат");//Название
    this->setFixedSize(this->geometry().width(),this->geometry().height());//Запрет изменения размеров окна
    QString IpRange = "(?:[0-1]?[0-9]?[0-9]|2[0-4][0-9]|25[0-5])"; //вспом. переменная для установки QRegularExpression
    QRegularExpression IpRegex ("^" + IpRange
                                + "(\\." + IpRange + ")"
                                + "(\\." + IpRange + ")"
                                + "(\\." + IpRange + ")$"); //для валидатора ipv4
    ipVal = new QRegularExpressionValidator(IpRegex,this); //выделяем память под валидатор ipv4, с указанием родителя для автоочистки памяти
    ui->lineEdit_Adress->setValidator(ipVal); //установка типа валидации


    QRegularExpression PortRegex("^[1-9]\\d{0,4}$"); //вспом. переменная для установки QRegularExpression
    //QRegularExpression PortRegex("[1-9]\\d{0,5}"); //вспом. переменная для установки QRegularExpression
    portVal = new QRegularExpressionValidator(PortRegex,this); //выделяем память под валидатор портов, с указанием родителя для автоочистки памяти
    ui->lineEdit_Port->setValidator(portVal); //установка типа валидации

    sCut = new QShortcut(this);
    sCut->setKey(Qt::CTRL + Qt::Key_Tab);
    connect(sCut, &QShortcut::activated, this, &MainWindow::sCutSlot);


    timer=new QTimer(this);//ЛЮБЕЗНО инициализируем таймер в куче, с указанием родителя для автоочистки памяти
    connect(timer, SIGNAL(timeout()), this, SLOT(timer_tik()));//подключаем таймер к слоту обработки
    counter=0;//стартовое значение
    isSpamming=false;//сейчас нет СПАМа

    ui->pushButton_Connect->hide();//прячем
    ui->pushButton_Create->hide();//прячем
    ui->pushButton_SendMes->hide();//прячем
    ui->pushButton_ShowAddress->hide();//прячем
    ui->pushButton_Disconnect->hide();//прячем
    ui->label_Adress->hide();//прячем
    ui->label_Port->hide();//прячем
    ui->lineEdit_Adress->hide();//прячем
    ui->lineEdit_Mes->hide();//прячем
    ui->lineEdit_Port->hide();//прячем
    ui->textEdit_input->hide();//прячем
    ui->textEdit_output->hide();//прячем
    ui->label_SPAM->hide();//прячем
    ui->label_SPAM_Int->hide();//прячем
    ui->comboBox_Int->hide();//прячем
    ui->lineEdit_SPAM->hide();//прячем
    ui->pushButton_SPAM->hide();//прячем
    ui->pushButton_Path->hide();
    ui->pushButton_Send_File->hide();
    ui->pushButton_Disconnect->setEnabled(false);//меняем возможность нажатия
    ui->pushButton_SendMes->setEnabled(false);//меняем возможность нажатия
    ui->lineEdit_Mes->setEnabled(false);//меняем возможность взаимодействия
    ui->pushButton_SPAM->setEnabled(false);//меняем возможность нажатия
    ui->lineEdit_SPAM->setEnabled(false);//меняем возможность взаимодействия
    ui->pushButton_Send_File->setEnabled(false);
    ui->pushButton_Downloads->hide();


    QPoint point;//для расположения кнопок
    point=ui->pushButton_Connect->pos();//берем координаты
    point.setY(250);//задаем новое значение
    ui->pushButton_Connect->move(point);//перемещаем
    point=ui->pushButton_Create->pos();//берем координаты
    point.setY(210);//задаем новое значение
    ui->pushButton_Create->move(point);

    point=ui->pushButton_ShowAddress->pos();//берем координаты
    point.setY(260);//задаем новое значение
    ui->pushButton_ShowAddress->move(point);//перемещаем

    point=ui->pushButton_Disconnect->pos();//берем координаты
    point.setY(300);//задаем новое значение
    ui->pushButton_Disconnect->move(point);//перемещаем

    adress=nullptr; //обнуляем
    TCPServer=nullptr;//обнуляем
    TCPSocket=nullptr;//обнуляем

    nextBlockSize = 0;

    name = qgetenv("USER");//узнаем имя пользователя
    if (name.isEmpty())
        name = qgetenv("USERNAME");
    //qDebug() << name;
    filePath = "C:\\Users\\" + name + "\\Downloads";//путь загрузки по умолчанию
    finalData.clear();


    tmpBlock = 0;
    size_of_incoming_file = 0;

    dataCame = 0;

    file= nullptr;

}

MainWindow::~MainWindow()//деструктор
{
    if(timer->isActive())//если активен
        ui->pushButton_SPAM->click();//остановка таймера
    if(TCPSocket!=nullptr)//если не удалён
    {
        TCPSocket->close();//обрываем предыдущее соединение и идем в слот очистки
    }
    if(adress!=nullptr)//если не удалён
    {
        adress->clear();//чистим
        delete adress;//удаляем
        adress = nullptr;//обнуляем
    }
    if(file!=nullptr)
    {
        file->close();
        delete file;
    }
    //сервер автоочищается, т.к. MainWindow его родитель
    delete ui; //чистим память класса
}

void MainWindow::fromClientDisconnection()//Слот отключения от клиента(для режима сервера)
{
    //qDebug() << "clean up/server regime";
    if(TCPSocket!=nullptr)//если не удален
    {
        if(timer->isActive())//если активен
        {
            ui->pushButton_SPAM->click();//нажимаем на кнопку
        }

        TCPSocket=nullptr;//обнуляем
    }
    ui->textEdit_input->append(QTime::currentTime().toString()+": "+"Клиент отключился");
    ui->pushButton_SPAM->setEnabled(false);//меняем возможность взаимодействия
    ui->pushButton_SendMes->setEnabled(false);//меняем возможность взаимодействия
    ui->lineEdit_Mes->setEnabled(false);//меняем возможность взаимодействия
    ui->lineEdit_SPAM->setEnabled(false);//меняем возможность взаимодействия
    ui->pushButton_Send_File->setEnabled(false);
}

void MainWindow::fromServerDisconnection()//Слот очистки памяти клиента (Для режима клиента)
{
    //qDebug() << "clean up/client regime";
    if(TCPSocket!=nullptr)//если не удален
    {
        if(timer->isActive())//если активен
            ui->pushButton_SPAM->click();//нажимаем на кнопку

        TCPSocket->deleteLater();//удаляем
        TCPSocket=nullptr;//обнуляем
    }
    if(adress!=nullptr)//если не удален
    {
        adress->clear();//чистим
        delete adress;//удаляем
        adress=nullptr;//обнуляем
    }

    ui->textEdit_input->append(QTime::currentTime().toString() + ": Вы были отключены от сервера");//фиксируем
    ui->pushButton_SendMes->setEnabled(false);//меняем возможность нажатия
    ui->pushButton_Connect->setEnabled(true);//меняем возможность нажатия
    ui->pushButton_Disconnect->setEnabled(false);//меняем возможность нажатия
    ui->pushButton_SPAM->setEnabled(false);//меняем возможность нажатия
    ui->lineEdit_Mes->setEnabled(false);//меняем возможность взаимодействия
    ui->lineEdit_SPAM->setEnabled(false);//меняем возможность взаимодействия
    ui->pushButton_Send_File->setEnabled(false);
    //qDebug() << "Alive";
}


void MainWindow::new_connection() //к нам подключились
{
    if(TCPSocket==nullptr)//Сервер свободен
    {
        TCPSocket=TCPServer->nextPendingConnection();//берем нового
        connect(TCPSocket,SIGNAL(readyRead()),this,SLOT(read_data()));//
        connect(TCPSocket, SIGNAL(disconnected()), this, SLOT(fromClientDisconnection()));//связка сигнал-слот
        ui->lineEdit_Mes->setEnabled(true);//меняем возможность взаимодействия
        ui->lineEdit_SPAM->setEnabled(true);//меняем возможность взаимодействия
        if(!ui->lineEdit_SPAM->text().isEmpty())//если не пусто
            ui->pushButton_SPAM->setEnabled(true);//меняем возможность взаимодействия
        if(!ui->lineEdit_Mes->text().isEmpty())//если не пусто
            ui->pushButton_SendMes->setEnabled(true);//меняем возможность взаимодействия
        ui->textEdit_input->append(QTime::currentTime().toString()+": "+"Клиент подключился");

        ui->pushButton_Send_File->setEnabled(true);

        QByteArray Data;
        int command =2;
        Data.clear();
        QDataStream out(&Data, QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_5_12);
        out << quint16(0) << command;
        out.device()->seek(0);
        out << quint16(quint16(Data.size()) - sizeof(quint16));
        TCPSocket->write(Data);

        return;
    }
    else
    {//Сервер занят
        QTcpSocket* tmp=TCPServer->nextPendingConnection();//Временный указатель на старый сокет
        QByteArray Data;
        int command =5;
        Data.clear();
        QDataStream out(&Data, QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_5_12);
        out << quint16(0) << command;
        out.device()->seek(0);
        out << quint16(quint16(Data.size()) - sizeof(quint16));
        tmp->write(Data);

        tmp->waitForBytesWritten(100);//ждем, чтобы код точно дошел
        tmp->close();//отключаем, т.к. сервер занят
        tmp=nullptr;//присваиваем значение наллптр
    }
}

void MainWindow::on_pushButton_Create_clicked() //создали соединение
{
    QPalette palE=ui->lineEdit_Port->palette(), palL=ui->label_Port->palette(); //палитры для покраса
    bool fl=true;//Флаг наличия ошибки
    if(ui->lineEdit_Port->text().isEmpty())//ничего нет
    {
        palE.setColor(QPalette::Text,Qt::red);//Красим
        palL.setColor(QPalette::WindowText,Qt::red);//Красим
        ui->lineEdit_Port->setPalette(palE);//ставим цвет
        ui->label_Port->setPalette(palL);//ставим цвет
        fl=false;
    }
    if(!fl)
    {//что-то не так
        QMessageBox::warning(this, "Внимание!", "Введите корректные данные");//вывод модального окна со злобно-ругательным сообщением для пользователя на экран
        return;
    }
    int port=ui->lineEdit_Port->text().toInt(); //берем порт
    if(port>65535)
    {
        QMessageBox::warning(this, "Внимание!", "Введите корректные данные");//вывод модального окна со злобно-ругательным сообщением для пользователя на экран
        return;
    }

    if(timer->isActive())//если активен
    {
        ui->pushButton_SPAM->click();//нажимаем на кнопку
    }

    if(TCPSocket!=nullptr)//если есть связь
    {
        TCPSocket->close();//обрываем
        TCPSocket=nullptr;//теперь ее нет
    }

    if(TCPServer!=nullptr)//если не удален
    {
        TCPServer->close();//обрываем
        delete TCPServer;//удаляем
        TCPServer=nullptr;//обнуляем
        ui->textEdit_input->append(QTime::currentTime().toString()+": "+"Сервер был удален");//фиксируем
    }
    //--------------------------------------------------------------------
    //    tmpServer = new QTcpServer;
    //    tmpServer->listen(QHostAddress::Any, quint16(port+1));
    //    connect(tmpServer, &QTcpServer::newConnection, this, &MainWindow::tmp_connection);

    TCPServer=new QTcpServer(this);//создаем новый сервак
    if(TCPServer->listen(QHostAddress::Any, quint16(port)))//слушаем сокеты
    {//порт свободен
        connect(TCPServer,SIGNAL(newConnection()),this,SLOT(new_connection()));//связка сигнал-слот
    }
    else
    {//порт занят
        QMessageBox::warning(this, "Ошибка", "Указанный порт уже испльзуется");//вывод модального окна со злобно-ругательным сообщением для пользователя на экран
        delete TCPServer;//чистим память под указатель на сервер
        TCPServer=nullptr;//присваиваем значение наллптр
        return;
    }

    ui->pushButton_Create->setText("Пересоздать сервер");//
    ui->textEdit_input->append(QTime::currentTime().toString() + ": Сервер создан на порту: "+ QString::number(port));//фиксация сообщения
    ui->pushButton_ShowAddress->setEnabled(true);//меняем возможность взаимодействия
    ui->textEdit_input->show();//меняем видимость
    ui->textEdit_output->show();//меняем видимость
    ui->pushButton_SendMes->show();//меняем видимость
    ui->lineEdit_Mes->show();//меняем видимость
    ui->label_SPAM->show();//меняем видимость
    ui->label_SPAM_Int->show();//меняем видимость
    ui->comboBox_Int->show();//меняем видимость
    ui->lineEdit_SPAM->show();//меняем видимость
    ui->pushButton_SPAM->show();//меняем видимость
    ui->pushButton_Path->show();
    ui->pushButton_Send_File->show();
    ui->pushButton_Downloads->show();
}

void MainWindow::on_pushButton_Connect_clicked() //подключаемся
{
    QPalette palE=ui->lineEdit_Port->palette(), palL=ui->label_Port->palette(), //палитры для покраса
            palEA=ui->lineEdit_Adress->palette(), palLA=ui->label_Adress->palette();
    bool fl=true;//Флаг наличия ошибки
    if(!isGoodAdress)//плохой адрес
    {
        palEA.setColor(QPalette::Text,Qt::red);//Красим
        palLA.setColor(QPalette::WindowText,Qt::red);//Красим
        ui->lineEdit_Adress->setPalette(palEA);//ставим цвет
        ui->label_Adress->setPalette(palLA);//ставим цвет
        fl=false;
    }
    if(ui->lineEdit_Port->text().isEmpty())//ничего нет
    {
        palE.setColor(QPalette::Text,Qt::red);//Красим
        palL.setColor(QPalette::WindowText,Qt::red);//Красим
        ui->lineEdit_Port->setPalette(palE);//ставим цвет
        ui->label_Port->setPalette(palL);//ставим цвет
        fl=false;
    }
    if(!fl)
    {//что-то не так
        QMessageBox::warning(this, "Внимание!", "Введите корректные данные");//вывод модального окна со злобно-ругательным сообщением для пользователя на экран
        return;
    }

    TCPSocket = new QTcpSocket(this);//выделяем память под сокет
    connect(TCPSocket,SIGNAL(readyRead()),this,SLOT(read_data()));//связка сигнал-слот
    connect(TCPSocket, SIGNAL(disconnected()), this, SLOT(fromServerDisconnection()));//связка сигнал-слот
    adress = new QHostAddress();//выделяем память под адресс
    adress->setAddress(ui->lineEdit_Adress->text());//устанавливаем адресс

    int port;//создаем порт
    port=ui->lineEdit_Port->text().toInt();//присваиваем значение
    TCPSocket->connectToHost(*adress,quint16(port));//пробуем подключиться

    TCPSocket->waitForConnected(100);//ждем
    if(TCPSocket->state() != QTcpSocket::ConnectedState)//проверка на успешность подключения
    {
        QMessageBox::warning(this, "Ошибка!", "Не удалось подключиться");//вывод модального окна со злобно-ругательным сообщением для пользователя на экран
        delete TCPServer;//освобождаем память указателя на сервер
        TCPServer=nullptr;//присваиваем наллптр
        delete adress;//удаляем
        adress = nullptr;//присваиваем наллптр
        return;
    }
    ui->pushButton_Connect->setEnabled(false);//меняем возможность взаимодействия
    ui->pushButton_Disconnect->setEnabled(true);//меняем возможность взаимодействия

    ui->pushButton_Send_File->setEnabled(true);

    ui->textEdit_input->show();//меняем видимость
    ui->textEdit_output->show();//меняем видимость
    ui->pushButton_SendMes->show();//меняем видимость
    ui->lineEdit_Mes->show();//меняем видимость
    ui->label_SPAM->show();//меняем видимость
    ui->label_SPAM_Int->show();//меняем видимость
    ui->comboBox_Int->show();//меняем видимость
    ui->lineEdit_SPAM->show();//меняем видимость
    ui->pushButton_SPAM->show();//меняем видимость
    ui->pushButton_Path->show();
    ui->pushButton_Send_File->show();
    ui->pushButton_Downloads->show();

}

void MainWindow::on_pushButton_Disconnect_clicked()//отключиться от сервера
{
    if(timer->isActive())//если активен
    {
        ui->pushButton_SPAM->click();//жмем кнопку
        ui->pushButton_SPAM->setEnabled(false);//меняем возможность взаимодействия
    }

    TCPSocket->close();//обрываем связь
    ui->pushButton_Connect->setEnabled(true);//меняем возможность взаимодействия
}

void MainWindow::on_lineEdit_Port_textChanged(const QString &arg1)//обработка поля порта
{
    QPalette palE=ui->lineEdit_Port->palette(), palL=ui->label_Port->palette();//cоздали палитры
    if(arg1.isEmpty()||arg1.toInt()>65535)//если пусто
    {
        palE.setColor(QPalette::Text,Qt::red);//Красим
        palL.setColor(QPalette::WindowText,Qt::red);//Красим
    }
    else//не пусто
    {
        palE.setColor(QPalette::Text,Qt::green);//Красим
        palL.setColor(QPalette::WindowText,Qt::green);//Красим
    }
    ui->lineEdit_Port->setPalette(palE);//ставим цвет
    ui->label_Port->setPalette(palL);//ставим цвет
}

void MainWindow::on_lineEdit_Adress_textChanged(const QString &arg1)//обработка поля адреса
{
    QPalette palE=ui->lineEdit_Adress->palette(), palL=ui->label_Adress->palette();//cоздали палитры
    QColor orange(255,165,0);//создаем цвет
    if(!arg1.isEmpty())//если не пусто
    {
        if(arg1.count(".")>=3&&arg1.right(1)!=".")//если последний символ не точка и есть всего 3 точки
        {
            palE.setColor(QPalette::Text,Qt::green);//Красим
            palL.setColor(QPalette::WindowText,Qt::green);//Красим
            isGoodAdress=true;//хороший адрес
        }
        else
        {
            palE.setColor(QPalette::Text,orange);//Красим
            palL.setColor(QPalette::WindowText,orange);//Красим
            isGoodAdress=false;//плохой адрес
        }
        ui->lineEdit_Adress->setPalette(palE);//ставим цвет
        ui->label_Adress->setPalette(palL);//ставим цвет
    }
    else//пусто
    {
        palE.setColor(QPalette::Text,Qt::red);//Красим
        palL.setColor(QPalette::WindowText,Qt::red);//Красим
        ui->lineEdit_Adress->setPalette(palE);//ставим цвет
        ui->label_Adress->setPalette(palL);//ставим цвет
    }
}

void MainWindow::on_pushButton_ShowAddress_clicked()//показать адресс
{
    QString localhostIP;//Название коллекции
    QList<QHostAddress> hostList = QNetworkInterface::allAddresses();//коллекция адресов нашего компа
    for (const QHostAddress& address: hostList) //перебор адресов из QList<QHostAddress> коллекции, с помещением ее элементов в adress типа const QHostAddress&
    {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && address.isLoopback()==false)//если найден адрес типа ipv4 и он не является петлевым адресом IPv6 или любым
            //из петлевых адресов IPv4
        {
            localhostIP = address.toString();//берем адрес
            ui->textEdit_input->append("Ваш адрес: "+localhostIP);//выводим адрес
            //break;//харе, уже все нашли, что искали
        }
    }
}

void MainWindow::on_radioButton_Client_clicked() //режим клиента
{
    ui->label_Adress->show();//меняем видимость
    ui->lineEdit_Adress->show();//меняем видимость
    ui->label_Port->show();//меняем видимость
    ui->lineEdit_Port->show();//меняем видимость
    ui->pushButton_Connect->show();//меняем видимость
    ui->pushButton_Create->hide();//меняем видимость
    ui->pushButton_Disconnect->show();//меняем видимость
    ui->pushButton_ShowAddress->hide();//меняем видимость
    ui->pushButton_Create->setText("Создать сервер");//меняем название
    //ui->radioButton_Server->setEnabled(false);

    if(timer->isActive())//если активен
        ui->pushButton_SPAM->click();//остановка таймера
    if(TCPSocket!=nullptr)//если не удалён
    {
        TCPSocket->close();//обрываем предыдущее соединение и идем в слот
    }
    if(TCPServer!=nullptr)//если не удалён
    {
        TCPServer->close();//обрываем предыдущее соединение и идем в слот
        delete TCPServer;//удаляем
        TCPServer=nullptr;//присваиваем наллптр
        ui->textEdit_input->append(QTime::currentTime().toString()+": "+"Сервер был удален");//фиксируем сообщение
    }

    if(adress!=nullptr)//если не удалён
    {
        adress->clear();//чистим
        delete adress;//удаляем
        adress = nullptr;//обнуляем
    }
}

void MainWindow::on_radioButton_Server_clicked() //режим сервера
{
    ui->label_Adress->hide();//меняем видимость
    ui->lineEdit_Adress->hide();//меняем видимость
    ui->label_Port->show();//меняем видимость
    ui->lineEdit_Port->show();//меняем видимость
    ui->pushButton_Connect->hide();//меняем видимость
    ui->pushButton_Create->show();//меняем видимость
    ui->pushButton_ShowAddress->show();//меняем видимость
    ui->pushButton_Disconnect->hide();//меняем видимость
    ui->pushButton_ShowAddress->setEnabled(false);//меняем возможность взаимодействия
    //ui->radioButton_Client->setEnabled(false);

    if(timer->isActive())//если активен
        ui->pushButton_SPAM->click();//остановка таймера
    if(TCPSocket!=nullptr)//если не удалён
    {
        TCPSocket->close();//обрываем предыдущее соединение и идем в слот
    }
    if(TCPServer!=nullptr)//если не удалён
    {
        TCPServer->close();//обрываем предыдущее соединение и идем в слот
        delete TCPServer;//удаляем
        TCPServer=nullptr;//присваиваем наллптр
    }

    if(adress!=nullptr)//если не удалён
    {
        adress->clear();//чистим
        delete adress;//удаляем
        adress = nullptr;//обнуляем
    }
}

void MainWindow::on_pushButton_SPAM_clicked()//начать СПАМ
{
    QPalette label(ui->label_SPAM->palette());//берем палитру
    bool fl=true;//флаг для проверки
    if(ui->lineEdit_SPAM->text().isEmpty())//в глазах пустота
    {
        label.setColor(QPalette::WindowText, Qt::red);//красим
        fl=false;//гг вп
    }
    else
    {
        label.setColor(QPalette::WindowText, Qt::black);//красим
    }
    ui->label_SPAM->setPalette(label);//установка палитры
    if(!fl)//гг вп
    {
        QMessageBox::warning(this, "Внимание!", "Введите корректные данные");//вывод модального окна со злобно-ругательным сообщением для пользователя на экран
        return;//дальше ты не пройдешь!
    }

    isSpamming=!isSpamming;//что сейчас происходит
    if(isSpamming)//елси спамим
    {
        ui->pushButton_SPAM->setText("Стоп");//новое название
        timer->start(10);//СТАРТУЕМ
        counter=10000;//начальное значение
    }
    else
    {
        ui->pushButton_SPAM->setText("Старт");//опять новое название
        counter =0;//НУЛЬ!
        timer->stop();//Моя остановочка
    }
}

void MainWindow::on_lineEdit_SPAM_textChanged(const QString)//обработчик текста СПАМа
{
    QPalette label(ui->label_SPAM->palette());//берем палитру
    if(ui->lineEdit_SPAM->text().isEmpty())//в глазах пустота
    {
        label.setColor(QPalette::WindowText, Qt::red);//красим
        ui->pushButton_SPAM->setEnabled(false);//меняем возможность взаимодействия
        if(timer->isActive())//если активен
            timer->stop();//Моя остановочка
        isSpamming=false;//что сейчас происходит
        ui->pushButton_SPAM->setText("Старт");//опять новое название
    }
    else
    {
        label.setColor(QPalette::WindowText, Qt::black);//красим
        ui->pushButton_SPAM->setEnabled(true);//меняем возможность взаимодействия
    }
    ui->label_SPAM->setPalette(label);//установка палитры
}

void MainWindow::timer_tik()//обработчик таймера
{
    int ind=ui->comboBox_Int->currentIndex();
    int array[] = {1000,500,100,50,10};
    interval=ind[array];
    counter++;//как C++ только counter++
    if(counter>interval)//если прошло норм времени
    {
        counter=0;//Все не опять, а снова
        QTime time=QTime::currentTime();//создаем текущее время
        QByteArray ba;//создаем переменную
        ba.clear();
        ba.append(ui->lineEdit_SPAM->text().toUtf8());//помещаем инфу

        QString str =ui->lineEdit_SPAM->text();//берем сообщение
        int command = 3;//команда отправки регулярного сообщения
        SendMessage(command, str);//отправляем
        ui->textEdit_output->append(time.toString()+": "+str);//фиксируем сообщение
    }
}

void MainWindow::keyPressEvent(QKeyEvent* e)//переопределение события нажатия кнопки
{
    if(e->key()==Qt::Key_Escape)//если нажали esc
    {
        close();//закрываемся
    }
    if(e->key()==Qt::Key_Return&&ui->lineEdit_Mes->hasFocus())//если нажали return и сфокусировались на поле для отправки
    {
        ui->pushButton_SendMes->click();//отправка сообщений
    }
}

void MainWindow::on_lineEdit_Mes_textChanged(const QString)//обработка текста сообщения
{
    if(ui->lineEdit_Mes->text().isEmpty())//если путо
    {
        ui->pushButton_SendMes->setEnabled(false);//меняем возможность взаимодействия
    }
    else
    {
        ui->pushButton_SendMes->setEnabled(true);//меняем возможность взаимодействия
    }
}

void MainWindow::SendMessage(int command, QString mes)//функция отправки сообщения
{
    QByteArray Data;//Объект класса
    Data.clear();//очищаем от мусора
    QDataStream out(&Data, QIODevice::WriteOnly);//создаем свой 'оператор' отправки
    out.setVersion(QDataStream::Qt_5_12);//установка версии
    out << quint16(0) << command << mes;//отправка сообщения (в начале резервируем 8 байт память под размер файла)
    out.device()->seek(0);//переходим в начало отправки
    out << quint16(quint16(Data.size()) - sizeof(quint16));//отправялем размер файла
    if(TCPSocket==nullptr||TCPSocket->write(Data) == -1)
    {
        QMessageBox::critical(this, "Error", "CANT WRITE");
        return;
    }
}

void MainWindow::SendMessage(int command)//перегрузка функции отправки сообщения
{
    QByteArray Data;//Объект класса
    Data.clear();//очищаем от мусора
    QDataStream out(&Data, QIODevice::WriteOnly);//создаем свой 'оператор' отправки
    out.setVersion(QDataStream::Qt_5_12);//установка версии
    out << quint16(0) << command;//отправка сообщения (в начале резервируем 8 байт память под размер файла)
    out.device()->seek(0);//переходим в начало отправки
    out << quint16(quint16(Data.size()) - sizeof(quint16));//отправялем размер файла
    if(TCPSocket==nullptr||TCPSocket->write(Data) == -1)
    {
        QMessageBox::critical(this, "Error", "CANT WRITE");
        return;
    }
}

void MainWindow::on_pushButton_SendMes_clicked() //отправить сообщение(общий слот)
{
    QString str =ui->lineEdit_Mes->text();//строка смски
    int command = 3;//команда
    SendMessage(command, str);//отправка
    ui->textEdit_output->append(QTime::currentTime().toString()+": "+ui->lineEdit_Mes->text());//фиксируем
    ui->lineEdit_Mes->clear();//чистим
}

void MainWindow::on_pushButton_Path_clicked()//выбор пути сохранения
{
    filePath = QFileDialog::getExistingDirectory(this,tr("Выберите путь сохранения"), filePath);//выбор файлового пути
    if(filePath.isEmpty())
    {//если имя пустое, то ошибка
        QMessageBox::information(this,"Ошибка","Путь не выбран",QMessageBox::Ok);//ошибОЧКА
        return;
    }
    //qDebug() << filePath;
}

void MainWindow::SendFile(QFile file_to_send)//НЕ ИСП. НЕ ГОТОВО ПЛОХО
{
    QByteArray fileInf;
    QByteArray Data;
    QString command;
    QString shortFileName;
    QDataStream out(&Data, QIODevice::WriteOnly);//создаем свой 'оператор' отправки
    out.setVersion(QDataStream::Qt_5_12);//установка версии

    fileInf=file_to_send.read(PACKET);
    out << quint64(0) << command << shortFileName << fileInf;//отправка сообщения (в начале резервируем 8 байт память под размер файла)
    out.device()->seek(0);//переходим в начало отправки
    //qDebug() << "1";
    out << quint64(quint64(Data.size()) - sizeof(quint64));//отправляем размер файла
    //qDebug() << "2";
    //НУЖНО ДЕЛИТЬ Data на части по 1 мебибайт
    TCPSocket->write(Data);
    TCPSocket->waitForBytesWritten(1000);
}

void MainWindow::on_pushButton_Send_File_clicked()//слот отправки файлов
{

    QString fileName = QFileDialog::getOpenFileName(this,tr("Выберите файл"), "C:\\Users\\" + name + "\\Desktop",tr( "All files (*.*) "));//открываем файл
    if(fileName.isEmpty())
    {//если имя пустое, то ошибка
        QMessageBox::information(this,"Ошибка","Файл не выбран",QMessageBox::Ok);//ошибОЧКА
        return;
    }
    //ALERT
    ui->textEdit_output->append(QTime::currentTime().toString()+": "+"Отправляем файл...");//фиксируем
    ui->pushButton_Send_File->setEnabled(false);//меняем возможность взаимодействия

    currentFileName = fileName;
    QFile file;//файл
    file.setFileName(fileName);//присвоили имя
    if (!file.open(QFile::ReadOnly))
    {//не открылся
        QMessageBox::critical(this, "Error", "CANT OPEN");//
        ui->textEdit_output->append(QTime::currentTime().toString()+": "+"Не получилось((");//фиксируем
        ui->pushButton_Send_File->setEnabled(true);//меняем возможность взаимодействия
        return;
    }


    QFileInfo fileInfo(file.fileName());//имя файла
    QString shortFileName(fileInfo.fileName());//присваиваем имя в строку
    //    int maxFileSize = 134217728;//макс. допустимый размер файла
    //    if(file.size()>maxFileSize)//если превышен допустимый размер файла
    //    {
    //        QMessageBox::information(this,"Ошибка","Размер файла не должен превышать "+ QString::number(maxFileSize) + " байт (128 мебибайт)",QMessageBox::Ok);//ошибОЧКА
    //        return;
    //    }
    QByteArray Data;//объект класса
    QByteArray fileInf;//прёмщик инфы

    int command = 1;//команда отправки
    qint64 file_size = file.size();
    while(!file.atEnd())
    {
        fileInf = file.read(PACKET);
        if(fileInf.toInt() == -1)
        {
            QMessageBox::critical(this, "Error", "CANT READ");
            return;
        }
        QDataStream out(&Data, QIODevice::WriteOnly);//создаем свой 'оператор' отправки
        out.setVersion(QDataStream::Qt_5_12);//установка версии
        out << quint16(0) << command << shortFileName << file_size << fileInf;//отправка сообщения (в начале резервируем 8 байт память под размер файла)
        out.device()->seek(0);//переходим в начало отправки
        out << quint16(quint16(Data.size()) - sizeof(quint16));//отправляем размер пакета данных

        if(TCPSocket==nullptr||TCPSocket->write(Data) == -1)
        {
//            QMessageBox::critical(this, "Error", "CANT WRITE");
//            file.close();
            return;
        }

        if(!TCPSocket->waitForBytesWritten(10000))//Ждем, чтобы оперативка не выжиралась
        {
            QMessageBox::critical(this, "!!!", "1");
            file.close();
            return;
        }
        qDebug() << "outblcok: " << quint16(quint16(Data.size()) - sizeof(quint16));
    }
    file.close();
}

void MainWindow::read_data() //пришли данные(ОБЩИЙ СЛОТ)
{
    //qDebug() << "Вызов номер: " + QString::number(debI++);
    QString str = "unexpected_command";//по умолчанию ошибка
    QString shortFileName;//имя файла
    int command = 0;//пришедшая команда
    QDataStream in(TCPSocket);//создаем свой 'оператор' приёма инфы
    in.setVersion(QDataStream::Qt_5_12);//установка версии
    if(in.status() == QDataStream::Ok)//если готов читать
    {
        //qDebug() << "read...";
        if(nextBlockSize == 0)//если есть что читать
        {
            //qDebug() << "nextblocksize=0";
            if(TCPSocket->bytesAvailable() < 2)//
            {
                qDebug() << "Finished reading";
                return;
            }
            in >> nextBlockSize;//читаем размер блока
            qDebug() << "nextBlockSize = " << nextBlockSize;
        }
        if(TCPSocket->bytesAvailable() < nextBlockSize)//пока не придет достаточно данных для чтения, возвращаемся из функции
        {
            qDebug() << "It is too early to read";
            return;
        }
        //qDebug() << "Reading complete!";
        in >> command;//читаем команду
        qDebug() << command;

        if(command == 1)
        {//Тесты без проверок
            QString curfileName;
            qint64 fileSize;
            QByteArray tmp;
            in >> curfileName;
            in >> fileSize;
            in >> tmp;

            if(file == nullptr)
            {
                file = new QFile(filePath +"\\"+ curfileName);
                file->open(QIODevice::WriteOnly);
                file->write(tmp);
                file->flush();//запихиваем сразу
                tmp.clear();
                if(file->size()==fileSize)
                {
                    file->close();
                    file->deleteLater();
                    file = nullptr;
                    str="Вы получили файл: " + curfileName;//мы получили файл ура
                    ui->textEdit_input->append(QTime::currentTime().toString().toUtf8()+ ": " + str);//фиксация сообщения
                    SendMessage(4);//отправляем сообщение о том, что все пришло
                    QByteArray someElse;
                    in >> someElse;//Сброс буфера ALERT
                    qDebug() << someElse;
                }
            }
            else
            {
                file->write(tmp);
                file->flush();//запихиваем сразу
                tmp.clear();
                if(file->size()==fileSize)
                {
                    file->close();
                    file->deleteLater();
                    file = nullptr;
                    str="Вы получили файл: " + curfileName;//мы получили файл ура
                    ui->textEdit_input->append(QTime::currentTime().toString().toUtf8()+ ": " + str);//фиксация сообщения
                    SendMessage(4);//отправляем сообщение о том, что все пришло
                    QByteArray someElse;
                    in >> someElse;//Сброс буфера ALERT
                    qDebug() << someElse;
                }
            }

            nextBlockSize = 0;
            if(file!=nullptr) read_data();
            //read_data();
            return;


            //            try
            //            {
            //                finalData.append(tmp);
            //            }
            //            catch (std::bad_alloc)//ПОЧЕМУ И КАК?! И КАК ФИКСИТЬ ALERT
            //            {//НУЖНО ФАЙЛ ВЫДЕЛЯТЬ В ХИПЕ И ТУДА ПИСАТЬ ИНФУ СРАЗУ, нельзя хранить в QByteArray
            //                SendMessage(6);
            //                TCPSocket->waitForBytesWritten();
            //                finalData.clear();
            //                TCPSocket->readAll();
            //                TCPSocket->close();
            //                //TCPSocket->waitForReadyRead();
            //                //TCPSocket->readAll();
            //                nextBlockSize = 0;
            //                QMessageBox::critical(this, "ERROR", "NO MEMORY");
            //                return;
            //            }
            //            if(finalData.size()==fileSize)
            //            {
            //                QFile file(filePath +"\\"+ curfileName); // путь сохранения файла
            //                if(!file.open(QIODevice::WriteOnly))//если не открылся
            //                {
            //                    qDebug() << "Не открылся";
            //                    return;
            //                }

            //                file.write(finalData);//пишем в файл
            //                file.waitForBytesWritten(1000);//ждем когда напишет
            //                file.flush();
            //                file.close();//закрываем файл
            //                finalData.clear();
            //                str="Вы получили файл: " + curfileName;//мы получили файл ура
            //                ui->textEdit_input->append(QTime::currentTime().toString().toUtf8()+ ": " + str);//фиксация сообщения
            //                SendMessage("GC_F_CAME");//отправляем сообщение о том, что все пришло
            //                nextBlockSize = 0;
            //                return;
            //            }
            //            nextBlockSize = 0;
            //            read_data();
            //            return;
        }
//        if(command==6)//файл не прибыл
//        {
//            ui->textEdit_output->append(QTime::currentTime().toString().toUtf8()+ ": " +"Ошибка, файл не доставлен");//ошибОЧКА
//            ui->pushButton_Send_File->setEnabled(true);//можно слать новый
//            nextBlockSize = 0;//все прочитали
//            return;
//        }
        if(command==4)//файл прибыл в пункт назначения
        {
            ui->textEdit_output->append(QTime::currentTime().toString().toUtf8()+ ": " +"Файл доставлен");//файл доставлен
            ui->pushButton_Send_File->setEnabled(true);//можно слать новый
            nextBlockSize = 0;//все прочитали
            return;
        }
        if(command==2)//команда подключенности
        {
            ui->lineEdit_Mes->setEnabled(true);
            str="Клиент подключился";
            ui->lineEdit_Mes->setEnabled(true);//меняем возможность взаимодействия
            ui->lineEdit_SPAM->setEnabled(true);//меняем возможность взаимодействия
            if(!ui->lineEdit_SPAM->text().isEmpty())//если не пусто
                ui->pushButton_SPAM->setEnabled(true);//меняем возможность взаимодействия
            if(!ui->lineEdit_Mes->text().isEmpty())//если не пусто
                ui->pushButton_SendMes->setEnabled(true);//меняем возможность взаимодействия
        }
        if(command==5)//команда занятости сервера
        {
            str="Сервер занят. Вы не подключены";
            ui->pushButton_Connect->setEnabled(true);//меняем возможность взаимодействия
            ui->textEdit_input->append(QTime::currentTime().toString()+": "+str.toUtf8());//пишем полученное сообщение
            TCPSocket->close();//обрываем связь
            //убираем лишнее оповещение о том, что мы отключены от сервера
            QTextCursor cursor = ui->textEdit_input->textCursor();//создаем курсор
            cursor.movePosition(QTextCursor::End);//меняем положение
            cursor.select(QTextCursor::LineUnderCursor);//выделяем линию вверху
            cursor.removeSelectedText();//удаляем выделенное
            cursor.deletePreviousChar();//удаляем return символ для переноса каретки(курсора) на вверхнюю линию
            ui->textEdit_input->setTextCursor(cursor);//устанавливаем курсор
            nextBlockSize = 0;//все прочитали
            return;
        }
        if(command==3)//если нужно просто прочитать текст
        {
            in >> str;//читаем
        }
//        if(command > 100)
//        {
//            nextBlockSize = 0;//все прочитали
//            //read_data();
//            return;
//        }

    }
    else
    {
        QMessageBox::critical(this, "Критическая ошибка", "QDataStreamError code: -1");//КРИТИЧЕСКАЯ ОШИБКА
        return;
        //qDebug() << "QDataStream: error";
    }
    nextBlockSize = 0;//все прочитали
    ui->textEdit_input->append(QTime::currentTime().toString().toUtf8()+ ": " + str);//фиксация сообщения
    //read_data();
}



void MainWindow::on_pushButton_Downloads_clicked()//слот открытия папки с загрузками
{
    QDesktopServices::openUrl(QUrl("file:///"+filePath, QUrl::TolerantMode));
}

void MainWindow::sCutSlot()//слот обработуи сигнала активации нажатия сочетания клавиш
{
    if(ui->radioButton_Client->isChecked())
    {
        ui->lineEdit_Port->setText("5015");
        ui->lineEdit_Adress->setText("127.0.0.1");
        ui->pushButton_Connect->click();
    }
    if(ui->radioButton_Server->isChecked())
    {
        ui->lineEdit_Port->setText("5015");
        ui->pushButton_Create->click();
    }
}

