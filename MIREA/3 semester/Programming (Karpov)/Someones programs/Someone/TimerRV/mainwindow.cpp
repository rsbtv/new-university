#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : //конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("TimerRV");

    QIntValidator *my_IntValidator=new QIntValidator(1,86399);
    ui->lineEdit_forSec->setValidator(my_IntValidator);

    timer=new QTimer(this); //создаем экземпляр класса
    connect(timer,SIGNAL(timeout()),this,SLOT(timer_tick())); //соединили событие таймера со слотом
    counter=0; //инициализация счетчика
    timer->setInterval(10);
    timer->setTimerType(Qt::PreciseTimer);
    ui->lcdNumber->display("00:00:00.00");

    down_timer=new QTimer(this); //создаем экземпляр класса
    connect(down_timer,SIGNAL(timeout()),this,SLOT(down_timer_tick())); //соединили событие таймера со слотом
    ui->lcdNumber_down->display("00:00:00");
    timer->setTimerType(Qt::PreciseTimer);

    regulator_timer=new QTimer(this); //создаем экземпляр класса
    connect(regulator_timer,SIGNAL(timeout()),this,SLOT(timer_regulator_tick())); //соединили событие таймера со слотом
    //regulator_counter=0;
    regulator_timer->setInterval(1000);
    timer->setTimerType(Qt::PreciseTimer);
    ui->lcdNumber_third->display("00:00:00");

    ui->label_BOOM->hide();
    down_timer->setInterval(1000); //1 sec

    ui->pushButton_pause->setEnabled(false);

}

MainWindow::~MainWindow() //деструктор
{
    delete ui;
}

void MainWindow::timer_tick() //То, что будет вызываться по таймеру
{
    if (counter==0)
    {
        ui->pushButton_pause->setEnabled(false);
    }
    else
    {
        ui->pushButton_pause->setEnabled(true);
    }

    counter++;
    QString str;
    int h,m,sec,s_sec; //часы, минуты, секунды и сотые секунды
    s_sec=counter%100;
    sec=counter/100;
    m=sec/60;
    sec=sec%60;
    h=m/60;
    m=m%60;

    str.clear();

    if (h<10)
    {
        str.append("0");
    }
    str.append(QString::number(h));
    str.append(":");
    if (m<10)
    {
        str.append("0");
    }
    str.append(QString::number(m));
    str.append(":");
    if (sec<10)
    {
        str.append("0");
    }
    str.append(QString::number(sec));
    str.append(".");
    if (s_sec<10)
    {
        str.append("0");
    }
    str.append(QString::number(s_sec));

    ui->lcdNumber->display(str);

}

void MainWindow::on_pushButton_start_clicked() //кнопка старт
{
    counter=0;
    timer->start(10); //10 msec (0.01 sec)
    ui->pushButton_pause->setEnabled(true);
}

void MainWindow::on_pushButton_stop_clicked() //кнопка стоп
{
    timer->stop();
}

void MainWindow::on_pushButton_pause_clicked() //кнопка паузы
{
    if (timer->isActive())
    {
        timer->stop();
    }
    else
    {
        timer->start(10);
    }
}

void MainWindow::down_timer_tick() //То, что будет вызываться по таймеру
{
    if (down_counter==0)
    {
        down_timer->stop();
        ui->pushButton_stop->click();
        regulator_timer->stop();
        ui->label_BOOM->setVisible(true);
        ui->pushButton_start->setEnabled(false);
        ui->pushButton_stop->setEnabled(false);
        ui->pushButton_pause->setEnabled(false);
        ui->spinBox_start->setEnabled(false);
        ui->spinBox_finish->setEnabled(false);
        ui->pushButton_begin->setEnabled(false);
    }
    else
    {
        down_counter--;
        QString str;
        int h,m,sec; //часы, минуты, секунды

        sec=down_counter%60;
        m=down_counter/60;
        sec=sec%60;
        h=m/60;
        m=m%60;

        str.clear();

        if (h<10)
        {
            str.append("0");
        }
        str.append(QString::number(h));
        str.append(":");
        if (m<10)
        {
            str.append("0");
        }
        str.append(QString::number(m));
        str.append(":");
        if (sec<10)
        {
            str.append("0");
        }
        str.append(QString::number(sec));

        ui->lcdNumber_down->display(str);

//        if (down_counter==0)
//        {
//            down_timer->stop();
//            ui->pushButton_stop->click();
//            ui->label_BOOM->setVisible(true);
//            ui->pushButton_start->setEnabled(false);
//            ui->pushButton_stop->setEnabled(false);
//            ui->pushButton_pause->setEnabled(false);
//        }
    }
}


void MainWindow::on_pushButton_armagedon_clicked() //запуск обратного отсчета
{
//    ui->pushButton_armagedon->setEnabled(false);
//    ui->lineEdit_forSec->setEnabled(false);
//    bool flag=true;
//    down_counter=ui->lineEdit_forSec->text().toInt(&flag); //инициализация счетчика
    if (ui->lineEdit_forSec->text()==nullptr)
    {
        QMessageBox::warning(this,"","Задайте значение обратного отсчета");
        return;
    }
    if (down_counter==0)
    {
        QMessageBox::warning(this,"","Армагедон не может начаться мгновенно");
        ui->pushButton_armagedon->setEnabled(true);
        ui->lineEdit_forSec->setEnabled(true);
        return;
    }
    down_timer->start();
    ui->pushButton_armagedon->setEnabled(false);
    ui->lineEdit_forSec->setEnabled(false);
    //down_counter=60;
//    bool flag=true;
//    down_counter=ui->lineEdit_forSec->text().toInt(&flag); //инициализация счетчика
//    if (flag)
//    {
//        down_timer->start();
//        ui->pushButton_armagedon->setEnabled(false);
//        ui->lineEdit_forSec->setEnabled(false);
//    }

}

void MainWindow::on_lineEdit_forSec_textChanged(const QString &arg1) //возвращаем необходимый интерфейс при смене значения обратного отсчета
{

    down_counter=ui->lineEdit_forSec->text().toInt(); //инициализация счетчика

    Q_UNUSED(arg1);

    ui->pushButton_start->setEnabled(true);
    ui->pushButton_stop->setEnabled(true);
    //ui->pushButton_pause->setEnabled(true);
    ui->pushButton_armagedon->setEnabled(true);

    QString str;
    int h,m,sec; //часы, минуты, секунды

    sec=down_counter%60;
    m=down_counter/60;
    sec=sec%60;
    h=m/60;
    m=m%60;

    str.clear();

    if (h<10)
    {
        str.append("0");
    }
    str.append(QString::number(h));
    str.append(":");
    if (m<10)
    {
        str.append("0");
    }
    str.append(QString::number(m));
    str.append(":");
    if (sec<10)
    {
        str.append("0");
    }
    str.append(QString::number(sec));

    ui->lcdNumber_down->display(str);

}

void MainWindow::timer_regulator_tick() //То, что будет вызываться по таймеру
{

//    if (regulator_counter==ui->spinBox_finish->value() && ui->spinBox_finish->value()>=ui->spinBox_start->value())
//    {
//        regulator_timer->stop();
//        ui->spinBox_finish->setEnabled(true);
//        ui->spinBox_start->setEnabled(true);
//        ui->pushButton_start->setEnabled(true);
//        ui->pushButton_stop->setEnabled(true);
//        ui->pushButton_pause->setEnabled(true);
//        ui->pushButton_begin->setEnabled(true);
//        return;
//    }
//    else if (regulator_counter==ui->spinBox_start->value() && ui->spinBox_start->value()>ui->spinBox_finish->value())
//    {
//        regulator_timer->stop();
//        ui->spinBox_finish->setEnabled(true);
//        ui->spinBox_start->setEnabled(true);
//        ui->pushButton_start->setEnabled(true);
//        ui->pushButton_stop->setEnabled(true);
//        ui->pushButton_pause->setEnabled(true);
//        ui->pushButton_begin->setEnabled(true);
//        return;
//    }

    if (regulator_counter==ui->spinBox_start->value()+ui->spinBox_finish->value())
    {
        regulator_timer->stop();
        ui->spinBox_finish->setEnabled(true);
        ui->spinBox_start->setEnabled(true);
//        ui->pushButton_start->setEnabled(true);
//        ui->pushButton_stop->setEnabled(true);
//        ui->pushButton_pause->setEnabled(true);
        ui->pushButton_begin->setEnabled(true);
        return;
    }
    else
    {
        regulator_counter++;
        QString str;
        int h,m,sec; //часы, минуты, секунды и сотые секунды
        sec=regulator_counter%60;
        m=sec/60;
        sec=sec%60;
        h=m/60;
        m=m%60;

        str.clear();

        if (h<10)
        {
            str.append("0");
        }
        str.append(QString::number(h));
        str.append(":");
        if (m<10)
        {
            str.append("0");
        }
        str.append(QString::number(m));
        str.append(":");
        if (sec<10)
        {
            str.append("0");
        }
        str.append(QString::number(sec));

        ui->lcdNumber_third->display(str);
    }
}

void MainWindow::on_pushButton_begin_clicked() //работа первого таймера по заданным параметрам
{
    //ui->lcdNumber->display("00:00:00.00");
    ui->spinBox_start->setEnabled(false);
    ui->spinBox_finish->setEnabled(false);
//    ui->pushButton_start->setEnabled(false);
//    ui->pushButton_stop->setEnabled(false);
//    ui->pushButton_pause->setEnabled(false);
    ui->pushButton_begin->setEnabled(false);
//    if (timer->isActive())
//    {
//        timer->stop();
//        ui->lcdNumber->display("00:00:00.00");
//    }
    int valueStart=ui->spinBox_start->value()*1000;
    int valueFinish=ui->spinBox_finish->value()*1000;
//    if (valueStart>=valueFinish)
//    {
//        QMessageBox::warning(this,"","Значение времени остановки таймера должно быть больше, чем значение времени его запуска");
//        regulator_timer->stop();
//        ui->spinBox_finish->setEnabled(true);
//        ui->spinBox_start->setEnabled(true);
//        ui->pushButton_start->setEnabled(true);
//        ui->pushButton_stop->setEnabled(true);
//        ui->pushButton_pause->setEnabled(true);
//        ui->pushButton_begin->setEnabled(true);
//        return;
//    }
    regulator_counter=0;
    regulator_timer->start(1000); //1 sec
    //counter=0;


    QTimer::singleShot(valueStart,this,SLOT(on_pushButton_start_clicked()));
    QTimer::singleShot(valueFinish+valueStart,this,SLOT(on_pushButton_stop_clicked()));



}

