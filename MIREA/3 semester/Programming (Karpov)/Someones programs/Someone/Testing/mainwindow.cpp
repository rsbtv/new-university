#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) //конструктор
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("Testing");

    ui->lcdNumber_remain->hide();
    ui->lcdNumber_spent->hide();
    ui->label_remain->hide();
    ui->label_spent->hide();
    ui->groupBox_forQuestions->hide();
    ui->radioButton_question1->hide();
    ui->radioButton_question2->hide();
    ui->radioButton_question3->hide();
    ui->radioButton_question4->hide();
    ui->label_forQuestions->hide();
    ui->radioButton_option1->hide();
    ui->radioButton_option2->hide();
    ui->radioButton_option3->hide();
    ui->radioButton_option4->hide();
    ui->pushButton_end->hide();
    ui->groupBox_support->hide();

    int h=this->height();
    int w=this->width();

    label_res->setGeometry(w/2-120,h/2-150,350,30);
    label_res->hide();

    tb_res->setRowCount(6);
    tb_res->setColumnCount(2);
    tb_res->setGeometry(w/2-100,h/2-100,202,182);
    tb_res->horizontalHeader()->hide();
    tb_res->verticalHeader()->hide();
    for (int i=0;i<6;i++)
    {
        for (int j=0;j<2;j++)
        {
            QTableWidgetItem *item=tb_res->item(i,j);
            if (item==nullptr)
            {
                item=new QTableWidgetItem;
                tb_res->setItem(i, j, item);
            }

            if (i==0 && j==0)
            {
                item->setText("№");
            }
            else if (i==0 && j==1)
            {
                item->setText("Результат");
            }
            else if (j==0 && i>=1)
            {
                item->setText(QString::number(i));
            }
            else if (j==1 && i>=1)
            {
                item->setText("n/a");
                item->setBackground(Qt::yellow);
            }
        }
    }
    tb_res->hide();

    test_again=new QPushButton(this);
    test_again->setGeometry(w/2-100,h/2+100,202,40);
    test_again->setText("Пройти тест заново");
    test_again->hide();
    connect(test_again,SIGNAL(clicked()),this,SLOT(ta_handleButton()));

    timer=new QTimer(this); //создаем экземпляр класса
    connect(timer,SIGNAL(timeout()),this,SLOT(timer_tick())); //соединили событие таймера со слотом
    counter=0; //инициализация счетчика
    timer->setInterval(1000);
    ui->lcdNumber_spent->display("00:00");

    down_timer=new QTimer(this); //создаем экземпляр класса
    connect(down_timer,SIGNAL(timeout()),this,SLOT(down_timer_tick())); //соединили событие таймера со слотом
    down_counter=10;
    down_timer->setInterval(1000);

    QString str2;
    int m,sec; //минуты и секунды
    sec=down_counter%60;
    m=down_counter/60;

    str2.clear();

    if (m<10)
    {
        str2.append("0");
    }
    str2.append(QString::number(m));
    str2.append(":");
    if (sec<10)
    {
        str2.append("0");
    }
    str2.append(QString::number(sec));

    ui->lcdNumber_remain->display(str2);

}

MainWindow::~MainWindow() //деструктор
{
    delete ui;
}

void MainWindow::timer_tick() //То, что будет вызываться по таймеру
{
    counter++;
    QString str;
    int m,sec; //минуты и секунды
    sec=counter%60;
    m=counter/60;

    str.clear();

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

    ui->lcdNumber_spent->display(str);
}

void MainWindow::down_timer_tick() //То, что будет вызываться по таймеру
{
    if (down_counter==1)
    {
        counter+=1;
        QString str;
        int m,sec; //минуты и секунды
        sec=counter%60;
        m=counter/60;

        str.clear();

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

        ui->lcdNumber_spent->display(str);

        label_res->setText("Время вышло!!! Выделенные " + str + " истекли!!!");
        timer->stop();
        down_timer->stop();
        ui->lcdNumber_remain->hide();
        ui->lcdNumber_spent->hide();
        ui->label_remain->hide();
        ui->label_spent->hide();
        ui->groupBox_forQuestions->hide();
        ui->radioButton_question1->hide();
        ui->radioButton_question2->hide();
        ui->radioButton_question3->hide();
        ui->radioButton_question4->hide();
        ui->label_forQuestions->hide();
        ui->radioButton_option1->hide();
        ui->radioButton_option2->hide();
        ui->radioButton_option3->hide();
        ui->radioButton_option4->hide();
        ui->pushButton_end->hide();
        ui->groupBox_support->hide();

        label_res->show();
        tb_res->show();
        test_again->show();
        return;
    }
    down_counter--;
    QString str;
    int m,sec; //минуты и секунды

    sec=down_counter%60;
    m=down_counter/60;

    str.clear();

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

    ui->lcdNumber_remain->display(str);

}

void MainWindow::on_pushButton_begin_clicked() //кнопка запуска тестирования
{
    ui->lcdNumber_remain->show();
    ui->lcdNumber_spent->show();
    ui->label_remain->show();
    ui->label_spent->show();
    ui->groupBox_support->show();
    ui->groupBox_forQuestions->show();
    ui->radioButton_question1->show();
    ui->radioButton_question2->show();
    ui->radioButton_question3->show();
    ui->radioButton_question4->show();
    ui->label_forQuestions->show();
    ui->radioButton_option1->show();
    ui->radioButton_option2->show();
    ui->radioButton_option3->show();
    ui->radioButton_option4->show();
    ui->pushButton_end->show();
    ui->pushButton_begin->hide();
    timer->start();
    down_timer->start();

    ui->radioButton_question1->click();
}


void MainWindow::on_radioButton_question1_clicked() //выбор первого вопроса
{
    ui->radioButton_option1->setAutoExclusive(false);
    ui->radioButton_option1->setChecked(false);
    ui->radioButton_option1->setAutoExclusive(true);

    ui->radioButton_option2->setAutoExclusive(false);
    ui->radioButton_option2->setChecked(false);
    ui->radioButton_option2->setAutoExclusive(true);

    ui->radioButton_option3->setAutoExclusive(false);
    ui->radioButton_option3->setChecked(false);
    ui->radioButton_option3->setAutoExclusive(true);

    ui->radioButton_option4->setAutoExclusive(false);
    ui->radioButton_option4->setChecked(false);
    ui->radioButton_option4->setAutoExclusive(true);

    ui->label_forQuestions->setText("Назовите столицу Японии:");
    ui->radioButton_option1->setText("Иокогама");
    ui->radioButton_option2->setText("Саппоро");
    ui->radioButton_option3->setText("Токио");
    ui->radioButton_option4->setText("Киото");
}


void MainWindow::on_radioButton_question2_clicked() //выбор второго вопроса
{
    ui->radioButton_option1->setAutoExclusive(false);
    ui->radioButton_option1->setChecked(false);
    ui->radioButton_option1->setAutoExclusive(true);

    ui->radioButton_option2->setAutoExclusive(false);
    ui->radioButton_option2->setChecked(false);
    ui->radioButton_option2->setAutoExclusive(true);

    ui->radioButton_option3->setAutoExclusive(false);
    ui->radioButton_option3->setChecked(false);
    ui->radioButton_option3->setAutoExclusive(true);

    ui->radioButton_option4->setAutoExclusive(false);
    ui->radioButton_option4->setChecked(false);
    ui->radioButton_option4->setAutoExclusive(true);

    ui->label_forQuestions->setText("Столицей какого государства является город Богота?");
    ui->radioButton_option1->setText("Колумбия");
    ui->radioButton_option2->setText("Коста-Рика");
    ui->radioButton_option3->setText("Венесуэла");
    ui->radioButton_option4->setText("Парагвай");
}


void MainWindow::on_radioButton_question3_clicked() //выбор третьего вопроса
{
    ui->radioButton_option1->setAutoExclusive(false);
    ui->radioButton_option1->setChecked(false);
    ui->radioButton_option1->setAutoExclusive(true);

    ui->radioButton_option2->setAutoExclusive(false);
    ui->radioButton_option2->setChecked(false);
    ui->radioButton_option2->setAutoExclusive(true);

    ui->radioButton_option3->setAutoExclusive(false);
    ui->radioButton_option3->setChecked(false);
    ui->radioButton_option3->setAutoExclusive(true);

    ui->radioButton_option4->setAutoExclusive(false);
    ui->radioButton_option4->setChecked(false);
    ui->radioButton_option4->setAutoExclusive(true);

    ui->label_forQuestions->setText("Назовите столицу Марокко:");
    ui->radioButton_option1->setText("Касабланка");
    ui->radioButton_option2->setText("Марракеш");
    ui->radioButton_option3->setText("Фес");
    ui->radioButton_option4->setText("Рабат");
}


void MainWindow::on_radioButton_question4_clicked() //выбор четвертого вопроса
{
    ui->radioButton_option1->setAutoExclusive(false);
    ui->radioButton_option1->setChecked(false);
    ui->radioButton_option1->setAutoExclusive(true);

    ui->radioButton_option2->setAutoExclusive(false);
    ui->radioButton_option2->setChecked(false);
    ui->radioButton_option2->setAutoExclusive(true);

    ui->radioButton_option3->setAutoExclusive(false);
    ui->radioButton_option3->setChecked(false);
    ui->radioButton_option3->setAutoExclusive(true);

    ui->radioButton_option4->setAutoExclusive(false);
    ui->radioButton_option4->setChecked(false);
    ui->radioButton_option4->setAutoExclusive(true);

    ui->label_forQuestions->setText("Столицей какого государства является город Гавана?");
    ui->radioButton_option1->setText("Доминиканская республика");
    ui->radioButton_option2->setText("Гаити");
    ui->radioButton_option3->setText("Куба");
    ui->radioButton_option4->setText("Никарагуа");
}


void MainWindow::on_radioButton_question5_clicked() //выбор пятого вопроса
{
    ui->radioButton_option1->setAutoExclusive(false);
    ui->radioButton_option1->setChecked(false);
    ui->radioButton_option1->setAutoExclusive(true);

    ui->radioButton_option2->setAutoExclusive(false);
    ui->radioButton_option2->setChecked(false);
    ui->radioButton_option2->setAutoExclusive(true);

    ui->radioButton_option3->setAutoExclusive(false);
    ui->radioButton_option3->setChecked(false);
    ui->radioButton_option3->setAutoExclusive(true);

    ui->radioButton_option4->setAutoExclusive(false);
    ui->radioButton_option4->setChecked(false);
    ui->radioButton_option4->setAutoExclusive(true);

    ui->label_forQuestions->setText("Назовите столицу Турции:");
    ui->radioButton_option1->setText("Стамбул");
    ui->radioButton_option2->setText("Анкара");
    ui->radioButton_option3->setText("Анталья");
    ui->radioButton_option4->setText("Измир");
}


void MainWindow::on_pushButton_end_clicked() //кнопка завершения тестрирования
{
    QString str;
    int m,sec; //минуты и секунды
    sec=counter%60;
    m=counter/60;

    str.clear();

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
    label_res->setText("Тест завершен! Всего затрачено времени " + str);

    timer->stop();
    down_timer->stop();
    ui->lcdNumber_remain->hide();
    ui->lcdNumber_spent->hide();
    ui->label_remain->hide();
    ui->label_spent->hide();
    ui->groupBox_forQuestions->hide();
    ui->radioButton_question1->hide();
    ui->radioButton_question2->hide();
    ui->radioButton_question3->hide();
    ui->radioButton_question4->hide();
    ui->label_forQuestions->hide();
    ui->radioButton_option1->hide();
    ui->radioButton_option2->hide();
    ui->radioButton_option3->hide();
    ui->radioButton_option4->hide();
    ui->pushButton_end->hide();
    ui->groupBox_support->hide();

    label_res->show();
    tb_res->show();
    test_again->show();
}


void MainWindow::on_radioButton_option1_clicked() //выбор первого варианта ответа
{
    if (ui->radioButton_question2->isChecked())
    {
        tb_res->item(2,1)->setText("+");
        tb_res->item(2,1)->setBackground(Qt::green);
        ui->radioButton_question2->setEnabled(false);
    }

    if (ui->radioButton_question1->isChecked())
    {
        tb_res->item(1,1)->setText("-");
        tb_res->item(1,1)->setBackground(Qt::red);
        ui->radioButton_question1->setEnabled(false);
    }

    if (ui->radioButton_question3->isChecked())
    {
        tb_res->item(3,1)->setText("-");
        tb_res->item(3,1)->setBackground(Qt::red);
        ui->radioButton_question3->setEnabled(false);
    }

    if (ui->radioButton_question4->isChecked())
    {
        tb_res->item(4,1)->setText("-");
        tb_res->item(4,1)->setBackground(Qt::red);
        ui->radioButton_question4->setEnabled(false);
    }

    if (ui->radioButton_question5->isChecked())
    {
        tb_res->item(5,1)->setText("-");
        tb_res->item(5,1)->setBackground(Qt::red);
        ui->radioButton_question5->setEnabled(false);
    }

}


void MainWindow::on_radioButton_option2_clicked() //выбор второго варианта ответа
{
    if (ui->radioButton_question5->isChecked())
    {
        tb_res->item(5,1)->setText("+");
        tb_res->item(5,1)->setBackground(Qt::green);
        ui->radioButton_question5->setEnabled(false);
    }

    if (ui->radioButton_question1->isChecked())
    {
        tb_res->item(1,1)->setText("-");
        tb_res->item(1,1)->setBackground(Qt::red);
        ui->radioButton_question1->setEnabled(false);
    }

    if (ui->radioButton_question2->isChecked())
    {
        tb_res->item(2,1)->setText("-");
        tb_res->item(2,1)->setBackground(Qt::red);
        ui->radioButton_question2->setEnabled(false);
    }

    if (ui->radioButton_question3->isChecked())
    {
        tb_res->item(3,1)->setText("-");
        tb_res->item(3,1)->setBackground(Qt::red);
        ui->radioButton_question3->setEnabled(false);
    }

    if (ui->radioButton_question4->isChecked())
    {
        tb_res->item(4,1)->setText("-");
        tb_res->item(4,1)->setBackground(Qt::red);
        ui->radioButton_question4->setEnabled(false);
    }
}


void MainWindow::on_radioButton_option3_clicked() //выбор третьего варианта ответа
{
    if (ui->radioButton_question1->isChecked())
    {
        tb_res->item(1,1)->setText("+");
        tb_res->item(1,1)->setBackground(Qt::green);
        ui->radioButton_question1->setEnabled(false);
    }

    if (ui->radioButton_question2->isChecked())
    {
        tb_res->item(2,1)->setText("-");
        tb_res->item(2,1)->setBackground(Qt::red);
        ui->radioButton_question2->setEnabled(false);
    }

    if (ui->radioButton_question3->isChecked())
    {
        tb_res->item(3,1)->setText("-");
        tb_res->item(3,1)->setBackground(Qt::red);
        ui->radioButton_question3->setEnabled(false);
    }

    if (ui->radioButton_question4->isChecked())
    {
        tb_res->item(4,1)->setText("+");
        tb_res->item(4,1)->setBackground(Qt::green);
        ui->radioButton_question4->setEnabled(false);
    }

    if (ui->radioButton_question5->isChecked())
    {
        tb_res->item(5,1)->setText("-");
        tb_res->item(5,1)->setBackground(Qt::red);
        ui->radioButton_question5->setEnabled(false);
    }
}


void MainWindow::on_radioButton_option4_clicked() //выбор четвертого варианта ответа
{
    if (ui->radioButton_question3->isChecked())
    {
        tb_res->item(3,1)->setText("+");
        tb_res->item(3,1)->setBackground(Qt::green);
        ui->radioButton_question3->setEnabled(false);
    }

    if (ui->radioButton_question1->isChecked())
    {
        tb_res->item(1,1)->setText("-");
        tb_res->item(1,1)->setBackground(Qt::red);
        ui->radioButton_question1->setEnabled(false);
    }

    if (ui->radioButton_question2->isChecked())
    {
        tb_res->item(2,1)->setText("-");
        tb_res->item(2,1)->setBackground(Qt::red);
        ui->radioButton_question2->setEnabled(false);
    }

    if (ui->radioButton_question4->isChecked())
    {
        tb_res->item(4,1)->setText("-");
        tb_res->item(4,1)->setBackground(Qt::red);
        ui->radioButton_question4->setEnabled(false);
    }

    if (ui->radioButton_question5->isChecked())
    {
        tb_res->item(5,1)->setText("-");
        tb_res->item(5,1)->setBackground(Qt::red);
        ui->radioButton_question5->setEnabled(false);
    }
}

void MainWindow::ta_handleButton() //обработка кнопки повторного прохождения тестирования
{
    counter=0;
    down_counter=10;
    label_res->hide();
    tb_res->hide();
    test_again->hide();

    ui->lcdNumber_spent->display("00:00");

    QString str2;
    int m,sec; //минуты и секунды
    sec=down_counter%60;
    m=down_counter/60;

    str2.clear();

    if (m<10)
    {
        str2.append("0");
    }
    str2.append(QString::number(m));
    str2.append(":");
    if (sec<10)
    {
        str2.append("0");
    }
    str2.append(QString::number(sec));

    ui->lcdNumber_remain->display(str2);

    ui->radioButton_question1->setEnabled(true);
    ui->radioButton_question2->setEnabled(true);
    ui->radioButton_question3->setEnabled(true);
    ui->radioButton_question4->setEnabled(true);
    ui->radioButton_question5->setEnabled(true);

    ui->radioButton_question1->setAutoExclusive(false);
    ui->radioButton_question1->setChecked(false);
    ui->radioButton_question1->setAutoExclusive(true);

    ui->radioButton_question2->setAutoExclusive(false);
    ui->radioButton_question2->setChecked(false);
    ui->radioButton_question2->setAutoExclusive(true);

    ui->radioButton_question3->setAutoExclusive(false);
    ui->radioButton_question3->setChecked(false);
    ui->radioButton_question3->setAutoExclusive(true);

    ui->radioButton_question4->setAutoExclusive(false);
    ui->radioButton_question4->setChecked(false);
    ui->radioButton_question4->setAutoExclusive(true);

    ui->radioButton_question5->setAutoExclusive(false);
    ui->radioButton_question5->setChecked(false);
    ui->radioButton_question5->setAutoExclusive(true);

    ui->lcdNumber_remain->show();
    ui->lcdNumber_spent->show();
    ui->label_remain->show();
    ui->label_spent->show();
    ui->groupBox_support->show();
    ui->groupBox_forQuestions->show();
    ui->radioButton_question1->show();
    ui->radioButton_question2->show();
    ui->radioButton_question3->show();
    ui->radioButton_question4->show();
    ui->label_forQuestions->show();
    ui->radioButton_option1->show();
    ui->radioButton_option2->show();
    ui->radioButton_option3->show();
    ui->radioButton_option4->show();
    ui->pushButton_end->show();
    ui->pushButton_begin->hide();
    timer->start();
    down_timer->start();

    for (int i=0;i<6;i++)
    {
        for (int j=0;j<2;j++)
        {
            QTableWidgetItem *item=tb_res->item(i,j);
            if (item==nullptr)
            {
                item=new QTableWidgetItem;
                tb_res->setItem(i, j, item);
            }

            if (j==1 && i>=1)
            {
                item->setText("n/a");
                item->setBackground(Qt::yellow);
            }
        }
    }

    ui->radioButton_question1->click();
}
