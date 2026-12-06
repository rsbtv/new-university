#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : //конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    thrd1=new my_thread(); //создали поток 1
    thrd2=new my_thread(); //создали поток 2

    srand(200); //инициализация датчика псевдослучайных чисел

    llt1=new ll_thread;
    llt1->com=0;
    llt1->start();

    llt2=new ll_thread;
    llt2->com=0;
    llt2->start();

    llt3=new ll_thread;
    llt3->com=0;
    llt3->start();

    connect(llt1,SIGNAL(status_upd()),this,SLOT(potok_info()));
    connect(llt2,SIGNAL(status_upd()),this,SLOT(potok_info()));
    connect(llt3,SIGNAL(status_upd()),this,SLOT(potok_info()));
}

MainWindow::~MainWindow() //деструктор
{
    delete thrd1; //освободили память класса
    delete thrd2; //освободили память класса

//    delete llt1;
//    delete llt2;
//    delete llt3;

    delete ui;
}

void MainWindow::on_pushButton_run_clicked() //нажали кнопку старт
{
    thrd1->stch=rand()%10000; //записываем в счетчик потока случайное число в диапазоне от 0 до 9999 для имитации полезной нагрузки
    thrd1->start(); //запускаем поток на выполнение (будет работать переопределенный метод run)

    thrd2->stch=rand()%10000; //записываем в счетчик потока случайное число в диапазоне от 0 до 9999 для имитации полезной нагрузки
    thrd2->start(); //запускаем поток на выполнение (будет работать переопределенный метод run)

}

void MainWindow::on_pushButton_ShowStat_clicked() //нажали кнопку вывода статистики
{
    ui->textEdit->append("1: " + ((thrd1->stch>0)?QString::number(thrd1->stch)+ " msec":"worked")+ \
                         " - 2: " + ((thrd2->stch>0)?QString::number(thrd2->stch)+ " msec":"worked"));
}

void MainWindow::on_pushButton_ll_work_clicked() //кнопка команды работать
{
    ui->pushButton_ll_kill->setEnabled(false); //отключаем кнопки, чтобы пользователь не мешал работе потоков
    ui->pushButton_ll_work->setEnabled(false);

    llt1->com=1; //команда на старт
    llt1->random_sequence=rand()%100;
    llt1->mtx->unlock(); //освободили мьютекс (чтобы поток смог пройти команду lock и начать работать)

    llt2->com=1; //команда на старт
    llt2->random_sequence=rand()%100;
    llt2->mtx->unlock(); //освободили мьютекс (чтобы поток смог пройти команду lock и начать работать)

    llt3->com=1; //команда на старт
    llt3->random_sequence=rand()%100;
    llt3->mtx->unlock(); //освободили мьютекс (чтобы поток смог пройти команду lock и начать работать)
}

void MainWindow::on_pushButton_ll_kill_clicked() //кнопка команды умри
{
    ui->pushButton_ll_kill->setEnabled(false); //отключаем кнопки, чтобы пользователь не мешал работе потоков
    ui->pushButton_ll_work->setEnabled(false); //да и вообще, по завершении команды управлять будет нечем

    llt1->com=2; //команда на старт
    //llt1->random_sequence=rand()%100;
    llt1->mtx->unlock(); //освободили мьютекс (чтобы поток смог пройти команду lock и начать работать)

    llt2->com=2; //команда на старт
    //llt2->random_sequence=rand()%100;
    llt2->mtx->unlock(); //освободили мьютекс (чтобы поток смог пройти команду lock и начать работать)

    llt3->com=2; //команда на старт
    //llt3->random_sequence=rand()%100;
    llt3->mtx->unlock(); //освободили мьютекс (чтобы поток смог пройти команду lock и начать работать)
}
void MainWindow::potok_info(void) //слот для приема сигналов от потока ll_thread
{
    //история жизни

    if (llt1->com==3)
    {
        llt1->com=0;
        ui->textEdit->append("Thread 1 stopped after "+QString::number(llt1->stch)+ " msec hard work");
        counter_done+=1;
    }

    if (llt2->com==3)
    {
        llt2->com=0;
        ui->textEdit->append("Thread 2 stopped after "+QString::number(llt2->stch)+ " msec hard work");
        counter_done+=1;
    }

    if (llt3->com==3)
    {
        llt3->com=0;
        ui->textEdit->append("Thread 3 stopped after "+QString::number(llt3->stch)+ " msec hard work");
        counter_done+=1;
    }

    if (counter_done==3)
    {
        ui->textEdit->append("Ready to celebrate another birthday");
        ui->textEdit->append("");
        ui->pushButton_ll_work->setEnabled(true);
        ui->pushButton_ll_kill->setEnabled(true);
        counter_done=0;
        birthday_counter+=1;
    }

    //некролог

    if (llt1->com==4)
    {
        llt1->com=0;
        ui->textEdit->append("Thread 1 ended after "+QString::number(llt1->stch)+ " msec crying");
        counter_dead+=1;
        delete llt1;
    }

    if (llt2->com==4)
    {
        llt2->com=0;
        ui->textEdit->append("Thread 2 ended after "+QString::number(llt2->stch)+ " msec crying");
        counter_dead+=1;
        delete llt2;
    }

    if (llt3->com==4)
    {
        llt3->com=0;
        ui->textEdit->append("Thread 3 ended after "+QString::number(llt3->stch)+ " msec crying");
        counter_dead+=1;
        delete llt3;
    }

    if (counter_dead==3)
    {
        ui->textEdit->append("Threads died at the age of "+QString::number(birthday_counter)+ " RIPchik:((");
        ui->pushButton_ll_work->setEnabled(false);
        ui->pushButton_ll_kill->setEnabled(false);
        counter_dead=0;
    }


}

void MainWindow::on_spinBox_threadsCounter_valueChanged(int arg1) //устанавливаем количество потоков
{

}


