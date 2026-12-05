#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    //ui->label_RES->hide();//другой способ
    //отключено, так как есть в радиокнорпке
    //ui->radioButton_SUM->click(); //имитация клика мыши на радиокнопке
    ui->label_ERROR->hide();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_radioButton_SUM_clicked() //настраиваем интерфейс об ошибке
{
    ui->label_OP2->show();
    ui->lineEdit_OP2->show();
    ui->label_OP1->setText("Слагаемое 1");
    ui->label_OP2->setText("Слагаемое 2");
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Сумма");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_SUB_clicked()//Настраиваем интерфейс орб ошибке
{
    ui->label_OP2->show();
    ui->lineEdit_OP2->show();
    ui->label_OP1->setText("Вычитаемое");
    ui->label_OP2->setText("Вычитатель");
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Разность");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_MUL_clicked()//Настраиваем интерфейс об ошибке
{
    ui->label_OP2->show();
    ui->lineEdit_OP2->show();
    ui->label_OP1->setText("Первый множитель");
    ui->label_OP2->setText("Второй множитель");
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Произведение");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_DIV_clicked()//Настраиваем интерфейс об ошибке
{
    ui->label_OP2->show();
    ui->lineEdit_OP2->show();
    ui->label_OP1->setText("Делимое");
    ui->label_OP2->setText("Делитель");
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Частное");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_SQR_clicked()//Настраиваем интерфейс об ошибке
{
    ui->label_OP1->setText("Аргумент");
    ui->label_OP2->hide();
    ui->lineEdit_OP2->hide();
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Результат");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_SINUS_clicked()//Настраиваем интерфейс об ошибке
{
    ui->label_OP1->setText("Аргумент в радианах");
    ui->label_OP2->hide();
    ui->lineEdit_OP2->hide();
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Результат");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_COSINUS_clicked()//Настраиваем интерфейс об ошибке
{
    ui->label_OP1->setText("Аргумент в радианах");
    ui->label_OP2->hide();
    ui->lineEdit_OP2->hide();
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Результат");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_ARCSINUS_clicked()//Настраиваем интерфейс об ошибке
{
    ui->label_OP1->setText("Аргумент");
    ui->label_OP2->hide();
    ui->lineEdit_OP2->hide();
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Результат в радианах");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_ARCCOSINUS_clicked()//Настраиваем интерфейс об ошибке
{
    ui->label_OP1->setText("Аргумент");
    ui->label_OP2->hide();
    ui->lineEdit_OP2->hide();
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Результат в радианах");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_dgg_clicked() //Настраиваем интерфейс об ошибке
{
    ui->label_OP2->show();
    ui->lineEdit_OP2->show();
    ui->label_OP1->setText("Точка A: координата x,м");
    ui->label_OP2->setText("Точка A: координата y,м");
    ui->label_horlayout->show();
    ui->lineEdit_horlayout->show();
    ui->label_dircorner->show();
    ui->label_deegrees->show();
    ui->lineEdit_deegrees->show();
    ui->label_minutes->show();
    ui->lineEdit_minutes->show();
    ui->label_seconds->show();
    ui->lineEdit_seconds->show();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Координаты точки B");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_rgg_clicked()//Настраиваем интерфейс об ошибке
{
    ui->label_OP2->show();
    ui->lineEdit_OP2->show();
    ui->label_OP3->show();
    ui->lineEdit_OP3->show();
    ui->label_OP4->show();
    ui->lineEdit_OP4->show();
    ui->label_OP1->setText("Точка A: координата x,м");
    ui->label_OP2->setText("Точка A: координата y,м");
    ui->label_OP3->setText("Точка B: координата x,м");
    ui->label_OP4->setText("Точка B: координата y,м");
    ui->label_horlayout->hide();
    ui->lineEdit_horlayout->hide();
    ui->label_dircorner->hide();
    ui->label_deegrees->hide();
    ui->lineEdit_deegrees->hide();
    ui->label_minutes->hide();
    ui->lineEdit_minutes->hide();
    ui->label_seconds->hide();
    ui->lineEdit_seconds->hide();
    ui->pushButton->setText("Горизонтальное проложение и дирекционный угол");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_dgg_ter_clicked()//Настраиваем интерфейс об ошибке

{
    ui->label_OP2->show();
    ui->lineEdit_OP2->show();
    ui->label_OP1->setText("Точка A: координата x,м");
    ui->label_OP2->setText("Точка A: координата y,м");
    ui->label_horlayout->show();
    ui->lineEdit_horlayout->show();
    ui->label_dircorner->show();
    ui->label_deegrees->show();
    ui->lineEdit_deegrees->show();
    ui->label_minutes->show();
    ui->lineEdit_minutes->show();
    ui->label_seconds->show();
    ui->lineEdit_seconds->show();
    ui->label_OP3->hide();
    ui->lineEdit_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP4->hide();
    ui->pushButton->setText("Координаты точки B");
    ui->label_ERROR->setVisible(false);// Прячем сообщение об ошибке
    ui->label_RES->hide();//другой способ
}

void MainWindow::on_radioButton_math_clicked()
{
    ui->groupBox_math->show();
    ui->groupBox_geo->hide();
    ui->radioButton_SUM->click();
}

void MainWindow::on_radioButton_geo_clicked()
{
    ui->groupBox_math->hide();
    ui->groupBox_geo->show();
    ui->radioButton_dgg->click();
}

void MainWindow::on_pushButton_clicked()//кнопка вычислений
{
    double op1,op2,op3,op4,op_horlay,op_deg,op_min,op_sec,res;//переменные для операндов и результата
    QString stroka;//строка для преобразования
    bool flag;//признак успешности преобразования

    if (ui->radioButton_SUM->isChecked())//выбрано ли сложение?
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 1 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            stroka=ui->lineEdit_OP2->text();//копируем из поля ввода 2 в строку
            op2=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
            if ((flag) && !isnan(op2)) //проверка успешности преобразования
            {//успешно
                res=op1+op2;//сложение
                if (!isinf(res))//проверка результата на "бесконечность"
                {
                    ui->label_RES->setNum(res);//формируем результат
                    ui->label_RES->show();//отображаем результат
                    ui->label_ERROR->hide();//прячем предыдущую ошибку
                }
                else
                {
                    ui->label_ERROR->setText("Ответ бесконечен");
                    ui->label_ERROR->setVisible(true);//отображаем ошибку
                    ui->label_RES->setVisible(false);//прячем предыдущий результат
                }
            }
            else
            {//не успешно
                ui->label_ERROR->setText("Ошибка в слагаемом 2");//формируем сообщение об ошибке
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в слагаемом 1");//формируем сообщение об ошибке
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }


    if (ui->radioButton_SUB->isChecked())//выбрано ли вычитание?
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 1 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            stroka=ui->lineEdit_OP2->text();//копируем из поля ввода 2 в строку
            op2=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
            if ((flag) && !isnan(op2)) //проверка успешности преобразования
            {//успешно
                res=op1-op2;//вычитание
                if (!isinf(res))//проверка результата на "бесконечность"
                {
                    ui->label_RES->setNum(res);//формируем результат
                    ui->label_RES->show();//отображаем результат
                    ui->label_ERROR->hide();//прячем предыдущую ошибку
                }
                else
                {
                    ui->label_ERROR->setText("Ответ бесконечен");
                    ui->label_ERROR->setVisible(true);//отображаем ошибку
                    ui->label_RES->setVisible(false);//прячем предыдущий результат
                }
            }
            else
            {//не успешно
                ui->label_ERROR->setText("Ошибка в вычитателе");//формируем сообщение об ошибке
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в вычитаемом");//формируем сообщение об ошибке
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }


    if (ui->radioButton_MUL->isChecked())//выбрано ли умножение?
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 1 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            stroka=ui->lineEdit_OP2->text();//копируем из поля ввода 2 в строку
            op2=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
            if ((flag) && !isnan(op2)) //проверка успешности преобразования
            {//успешно
                res=op1*op2;//умножение
                if (!isinf(res))//проверка результата на "бесконечность"
                {
                    ui->label_RES->setNum(res);//формируем результат
                    ui->label_RES->show();//отображаем результат
                    ui->label_ERROR->hide();//прячем предыдущую ошибку
                }
                else
                {
                    ui->label_ERROR->setText("Ответ бесконечен");
                    ui->label_ERROR->setVisible(true);//отображаем ошибку
                    ui->label_RES->setVisible(false);//прячем предыдущий результат
                }
            }
            else
            {//не успешно
                ui->label_ERROR->setText("Ошибка во втором множителе");//формируем сообщение об ошибке
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в первом множителе");//формируем сообщение об ошибке
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

    if (ui->radioButton_DIV->isChecked())//выбрано ли деление?
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 2 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            stroka=ui->lineEdit_OP2->text();//копируем из поля ввода 1 в строку
            op2=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага

            if (flag) //проверка успешности преобразования
            {//успешно
                if (!((op2>0) or (op2<0)))
                {//деление на 0
                    ui->label_ERROR->setText("Деление на 0");
                    ui->label_ERROR->setVisible(true);//отображаем ошибку
                    ui->label_RES->setVisible(false);//прячем предыдущий результат
                }
                else
                {
                    res=op1/op2;//деление
                    if (!isinf(res))//проверка результата на "бесконечность"
                    {
                        ui->label_RES->setNum(res);//формируем результат
                        ui->label_RES->show();//отображаем результат
                        ui->label_ERROR->hide();//прячем предыдущую ошибку
                    }
                    else
                    {
                        ui->label_ERROR->setText("Ответ бесконечен");
                        ui->label_ERROR->setVisible(true);//отображаем ошибку
                        ui->label_RES->setVisible(false);//прячем предыдущий результат
                    }
                }
            }
            else
            {//не успешно
                ui->label_ERROR->setText("Ошибка в делителе");//формируем сообщение об ошибке
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в делимом");//формируем сообщение об ошибке
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

    if (ui->radioButton_SQR->isChecked())//выбрана ли операция вычисления корня?
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 1 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            if (op1<0)
            {
                ui->label_ERROR->setText("Отрицательный аргумент");//формируем сообщение об ошибке
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
            else
            {
                res=sqrt(op1);//вычисление корня
                ui->label_RES->setNum(res);//формируем результат
                ui->label_RES->show();//отображаем результат
                ui->label_ERROR->hide();//прячем предыдущую ошибку
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в аргументе");
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

    if (ui->radioButton_SINUS->isChecked())//выбрана ли операция вычисления синуса
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 1 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            res=sin(op1);//вычисление синуса
            ui->label_RES->setNum(res);//формируем результат
            ui->label_RES->show();//отображаем результат
            ui->label_ERROR->hide();//прячем предыдущую ошибку
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в аргументе");
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

    if (ui->radioButton_COSINUS->isChecked())//выбрана ли операция вычисления косинуса
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 1 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            res=cos(op1);//вычисление косинуса
            ui->label_RES->setNum(res);//формируем результат
            ui->label_RES->show();//отображаем результат
            ui->label_ERROR->hide();//прячем предыдущую ошибку
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в аргументе");
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

    if (ui->radioButton_ARCSINUS->isChecked())//выбрана ли операция вычисления арксинуса?
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 1 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            if (abs(op1)>1)
            {
                ui->label_ERROR->setText("Аргумент, по модулю больший единицы");
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
            else
            {
                res=asin(op1);//вычисление арксинуса
                ui->label_RES->setNum(res);//формируем результат
                ui->label_RES->show();//отображаем результат
                ui->label_ERROR->hide();//прячем предыдущую ошибку
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в аргументе");
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

    if (ui->radioButton_ARCCOSINUS->isChecked())//выбрана ли операция вычисления арккосинуса?
    {
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода 1 в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            if (abs(op1)>1)
            {
                ui->label_ERROR->setText("Аргумент, по модулю больший единицы");
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
            else
            {
                res=acos(op1);//вычисление арккосинуса
                ui->label_RES->setNum(res);//формируем результат
                ui->label_RES->show();//отображаем результат
                ui->label_ERROR->hide();//прячем предыдущую ошибку
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в аргументе");
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

    if (ui->radioButton_dgg->isChecked())//выбрана ли операция расчета прямой геодезической задачи
    {
        QString res_dgg;//результат расчета прямой геодезической задачи
        double coordinate_Bx;//переменная, которая хранит координату x точки B
        double coordinate_By;//переменная, которая хранит координату y точки B
        double corner=0;//переменная, которая хранит значение угла в градусах
        double increment_x=0;//переменная, которая хранит значение приращения по x
        double increment_y=0;//переменная, которая хранит значение приращения по y
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода координаты х в строку
        op1=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
        if ((flag) && !isnan(op1))//проверка успешности преобразования
        {//успешно
            stroka=ui->lineEdit_OP2->text();//копируем из поля ввода координаты y в строку
            op2=stroka.toDouble(&flag);//преобразуем строку в текст с формированием флага
            if ((flag) && !isnan(op2)) //проверка успешности преобразования
            {//успешно
                stroka=ui->lineEdit_horlayout->text();//копируем из поля ввода горизонтального проложения в строку
                op_horlay=stroka.toDouble(&flag);
                if (flag && !isnan(op_horlay) && op_horlay>=0)
                {//успешно
                    stroka=ui->lineEdit_deegrees->text();//копируем из поля ввода градусов угла в строку
                    op_deg=stroka.toInt(&flag);
                    if (flag && !isnan(op_deg) && op_deg<=360)
                    {//успешно
                        stroka=ui->lineEdit_minutes->text();//копируем из поля ввода минут угла в строку
                        op_min=stroka.toInt(&flag);
                        if (flag && !isnan(op_min) && op_min<60)
                        {//успешно
                            stroka=ui->lineEdit_seconds->text();//копируем из поля ввода секунд угла в строку
                            op_sec=stroka.toInt(&flag);
                            if (flag && !isnan(op_sec) && op_sec<60)
                            {//успешно
                                corner=op_deg+op_min/60+op_sec/3600;
                                increment_x=op_horlay*cos(corner*M_PI/180);
                                increment_y=op_horlay*sin(corner*M_PI/180);
                                coordinate_Bx=op1+increment_x;
                                coordinate_By=op2+increment_y;
                                res_dgg="x=" + QString::number(coordinate_Bx) + "м, y=" + QString::number(coordinate_By) + "м";
                                ui->label_RES->setText(res_dgg);//формируем результат
                                ui->label_RES->show();//отображаем результат
                                ui->label_ERROR->hide();//прячем предыдущую ошибку
                            }
                            else
                            {//не успешно
                                ui->label_ERROR->setText("Ошибка в поле ввода секунд");//формируем сообщение об ошибке
                                ui->label_ERROR->setVisible(true);//отображаем ошибку
                                ui->label_RES->setVisible(false);//прячем предыдущий результат
                            }
                        }
                        else
                        {//не успешно
                            ui->label_ERROR->setText("Ошибка в поле ввода минут");//формируем сообщение об ошибке
                            ui->label_ERROR->setVisible(true);//отображаем ошибку
                            ui->label_RES->setVisible(false);//прячем предыдущий результат
                        }
                    }
                    else
                    {//не успешно
                        ui->label_ERROR->setText("Ошибка в поле ввода градусов");//формируем сообщение об ошибке
                        ui->label_ERROR->setVisible(true);//отображаем ошибку
                        ui->label_RES->setVisible(false);//прячем предыдущий результат
                    }
                }
                else
                {//не успешно
                    ui->label_ERROR->setText("Ошибка в поле ввода горизонтального проложения");//формируем сообщение об ошибке
                    ui->label_ERROR->setVisible(true);//отображаем ошибку
                    ui->label_RES->setVisible(false);//прячем предыдущий результат
                }
            }
            else
            {//не успешно
                ui->label_ERROR->setText("Ошибка в поле ввода координаты 'y' точки A");//формируем сообщение об ошибке
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в поле ввода координаты 'x' точки A");//формируем сообщение об ошибке
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

    if (ui->radioButton_rgg->isChecked())//выбрана ли операция расчета прямой геодезической задачи
    {
        QString res_rgg;//результат расчета прямой геодезической задачи
        double deg,mins,seconds=0;//переменные для хранения градусов, минут и секунд дирекционного угла
        double horlay=0;//переменная, которая хранит значение горизонтального проложения
        double corner=0;//переменная, которая хранит значение угла в градусах, минутах и секундах
        double increment_x=0;//переменная, которая хранит значение приращения по x
        double increment_y=0;//переменная, которая хранит значение приращения по y
        stroka=ui->lineEdit_OP1->text();//копируем из поля ввода координаты х точки A в строку
        op1=stroka.toInt(&flag);//преобразуем строку в текст с формированием флага
        if (flag && !isnan(op1))//проверка успешности преобразования
        {//успешно
            stroka=ui->lineEdit_OP2->text();//копируем из поля ввода координаты y точки A в строку
            op2=stroka.toInt(&flag);//преобразуем строку в текст с формированием флага
            if (flag && !isnan(op2)) //проверка успешности преобразования
            {//успешно
                stroka=ui->lineEdit_OP3->text();//копируем из поля ввода координаты x точки B в строку
                op3=stroka.toInt(&flag);
                if (flag && !isnan(op3))
                {//успешно
                    stroka=ui->lineEdit_OP4->text();//копируем из поля ввода координаты y точки B в строку
                    op4=stroka.toInt(&flag);
                    if (flag && !isnan(op4))
                    {//успешно

//                        if (int(op1)==int(op2)==int(op3)==int(op4))
//                        {
//                            res_rgg="Горизонтальное проложение="+QString::number(0)+"м, α="+QString::number(0)+"°"+QString::number(0)+"'"+QString::number(0)+"''";
//                            return;
//                        }

                        increment_x=op3-op1;   /*op_horlay*cos(corner*M_PI/180);*/
                        increment_y=op4-op2;   /*op_horlay*sin(corner*M_PI/180);*/
                        horlay=sqrt(increment_x*increment_x+increment_y*increment_y);
                        corner=atan(increment_y/increment_x)*180/M_PI;

                        if (increment_x>0 && increment_y>0)
                        {
                            //оставляем угол
                        }
                        else if (increment_x<0 && increment_y>0)
                        {
                            corner=180+corner;
                        }
                        else if (increment_x<0 && increment_y<0)
                        {
                            corner=180+corner;
                        }
                        else if (increment_x>0 && increment_y<0)
                        {
                            corner=360+corner;
                        }

                        deg=int(corner);
                        mins=(corner-deg)*60;
                        if (mins>=60)
                        {
                            mins=int(mins-60);
                            deg+=1;
                            if (isnan(mins))
                            {
                                mins=0;
                            }
                        }
                        else
                        {
                            seconds=(mins-int(mins))*60;
                            mins=int(mins);
                            if (seconds>=60)
                            {
                                seconds=int(seconds-60);
                                if (isnan(seconds))
                                {
                                    seconds=0;
                                }
                                mins+=1;
                                if (mins>=60)
                                {
                                    mins=int(mins-60);
                                    deg+=1;
                                    if (isnan(mins))
                                    {
                                        mins=0;
                                    }
                                }
                            }
                            else
                            {
                                seconds=int(seconds);
                                if (isnan(seconds))
                                {
                                    seconds=0;
                                }
                            }
                        }

                        if (int(op1)==int(op2) && int(op3)==int(op4) && int(op2)==int(op3))
                        {
                            res_rgg="Горизонтальное проложение="+QString::number(0)+"м, α="+QString::number(0)+"°"+QString::number(0)+"'"+QString::number(0)+"''";
                            ui->label_RES->setText(res_rgg);
                            ui->label_RES->show();
                            return;
                        }

                        res_rgg="Горизонтальное проложение="+QString::number(horlay)+"м, α="+QString::number(deg)+"°"+QString::number(mins)+"'"+QString::number(seconds)+"''";
                        ui->label_RES->setText(res_rgg);//формируем результат
                        ui->label_RES->show();//отображаем результат
                        ui->label_ERROR->hide();//прячем предыдущую ошибку

                    }
                    else
                    {//не успешно
                        ui->label_ERROR->setText("Ошибка в поле ввода координаты 'y' точки B");//формируем сообщение об ошибке
                        ui->label_ERROR->setVisible(true);//отображаем ошибку
                        ui->label_RES->setVisible(false);//прячем предыдущий результат
                    }
                }
                else
                {//не успешно
                    ui->label_ERROR->setText("Ошибка в поле ввода координаты 'x' точки B");//формируем сообщение об ошибке
                    ui->label_ERROR->setVisible(true);//отображаем ошибку
                    ui->label_RES->setVisible(false);//прячем предыдущий результат
                }
            }
            else
            {//не успешно
                ui->label_ERROR->setText("Ошибка в поле ввода координаты 'y' точки A");//формируем сообщение об ошибке
                ui->label_ERROR->setVisible(true);//отображаем ошибку
                ui->label_RES->setVisible(false);//прячем предыдущий результат
            }
        }
        else
        {//не успешно
            ui->label_ERROR->setText("Ошибка в поле ввода координаты 'x' точки A");//формируем сообщение об ошибке
            ui->label_ERROR->setVisible(true);//отображаем ошибку
            ui->label_RES->setVisible(false);//прячем предыдущий результат
        }
    }

}



