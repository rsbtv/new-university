#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    my_func();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::my_func()//тело нашей функции
{
    bool op1,op2;//операнды
    bool res;//результат (будет bool)
    int index;//код операции
    //сейчас 0 - серый, 1 - зеленый, 2 - красный, 3 - синий.
    //у меня будет false - красный, true - зелёный

//    if (ui->comboBox_op1->currentIndex()==0)
//        op1=false;
//   else
//        op1=true;
    //Так, как выше, делать НЕ НАДО!
    op1=ui->comboBox_op1->currentIndex()==1;
    op2=ui->comboBox_op2->currentIndex()==1;
    index=ui->comboBox_oper->currentIndex();//формируем код операции

    QPalette pal;//палитра
    pal=ui->centralWidget->palette();//берем текущую палитру

    switch (index)
    {

    case 0://конъюнкция
        ui->comboBox_op2->show();
        res=op1 && op2;
        break;
    case 1://дизъюнкция
        ui->comboBox_op2->show();
        res=op1 || op2;
        break;
    case 2://импликация
        ui->comboBox_op2->show();
        res=(!op1)||op2;
        break;
    case 3://эквивалентность
        ui->comboBox_op2->show();
        res=((!op1)||op2) && (op1||(!op2));
        break;
    case 4://исключающее "ИЛИ"
        ui->comboBox_op2->show();
        res=(op1||op2) && ((!op1)||(!op2));
        break;
    case 5://инверсия
        ui->comboBox_op2->hide();
        res=(!op1);
        break;

    }
    //У меня будут логические выражения, так как res будет bool. Никаких if выше!


    if (res)
        pal.setColor(QPalette::Window,Qt::green);
    else
        pal.setColor(QPalette::Window,Qt::red);

   // switch (res)
   // {
   // case false://серый
   //     pal.setColor(QPalette::Window,Qt::red);
   //     break;
   // case true://по боксу 1
   //     pal.setColor(QPalette::Window,Qt::green);
   //     break;
   // }
   // У меня будет if, так как res bool и 2 цвета


    ui->centralWidget->setAutoFillBackground(true);//включаем автозаливку
    ui->centralWidget->setPalette(pal);//присваиваем палитру


}

void MainWindow::on_comboBox_oper_currentIndexChanged(int)//выбор логической операции
{
    my_func();//вызов функции
}

void MainWindow::on_comboBox_op1_currentIndexChanged(int)//выбор первой операнды
{
    my_func();//вызов функции
}

void MainWindow::on_comboBox_op2_currentIndexChanged(int)//выбор второй операнды
{
    my_func();//вызов функции
}

