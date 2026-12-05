#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) //конструктор
{
    ui->setupUi(this);
    ui->radioButton_direct->setChecked(true);
    on_radioButton_direct_clicked();
}

MainWindow::~MainWindow() //деструктор
{
    delete ui;
}


void MainWindow::on_radioButton_direct_clicked() //прямая геодезическая задача
{
    //прячем лейблы дано с наклоном
    ui->label_inclAngle->hide();
    ui->label_inclGrad->hide();
    ui->label_inclMin->hide();
    ui->label_inclSec->hide();
    ui->lineEdit_inclGrad->hide();
    ui->lineEdit_inclMin->hide();
    ui->lineEdit_inclSec->hide();

    //прячем и очищаем лейблы решения
    ui->label_res3->hide();
    ui->label_res4->hide();
    ui->label_res3Num->clear();
    ui->label_res4Num->clear();
    ui->label_res3Num->hide();
    ui->label_res4Num->hide();

    //вписываем решение
    ui->label_res1->setText("Координаты Bx (в метрах):");
    ui->label_res1Num->clear();
    ui->label_res2->setText("Координаты By (в метрах):");
    ui->label_res2Num->clear();

    //показываем и вписываем дано
    ui->label_lenght->setText("Проложение:");
    ui->label_directAngle->show();
    ui->label_directAngle_grad->show();
    ui->label_directAngle_min->show();
    ui->label_directAngle_sec->show();
    ui->lineEdit_directAngle_min->show();
    ui->lineEdit_directAngle_sec->show();
    ui->lineEdit_directAngle_grad->show();
    ui->label_height->setText("Высота точки A:");

    //очищаем lineEdit`ы
    ui->lineEdit_coordAx->clear();
    ui->lineEdit_coordAy->clear();
    ui->lineEdit_directAngle_grad->clear();
    ui->lineEdit_directAngle_min->clear();
    ui->lineEdit_directAngle_sec->clear();
    ui->lineEdit_height->clear();
    ui->lineEdit_lenght->clear();
    ui->lineEdit_inclGrad->clear();
    ui->lineEdit_inclMin->clear();
    ui->lineEdit_inclSec->clear();
}


void MainWindow::on_radioButton_inversive_clicked()
{
    //прячем лейблы дано с наклоном
    ui->label_inclAngle->hide();
    ui->label_inclGrad->hide();
    ui->label_inclMin->hide();
    ui->label_inclSec->hide();
    ui->lineEdit_inclGrad->hide();
    ui->lineEdit_inclMin->hide();
    ui->lineEdit_inclSec->hide();

    //прячем лейблы из прямой задачи
    ui->label_directAngle_min->hide();
    ui->label_directAngle_sec->hide();
    ui->label_directAngle->hide();
    ui->label_directAngle_grad->hide();
    ui->lineEdit_directAngle_grad->hide();
    ui->lineEdit_directAngle_min->hide();
    ui->lineEdit_directAngle_sec->hide();

    //вписываем дано для обратной задачи
    ui->label_lenght->setText("Координаты Bx (в метрах):");
    ui->label_height->setText("Координаты By (в метрах):");

    //вписываем решение
    ui->label_res1->setText("Градусы:");
    ui->label_res2->setText("Минуты:");
    ui->label_res3->setText("Секунды:");
    ui->label_res4->setText("Проложение:");
    ui->label_res3->show();
    ui->label_res4->show();
    ui->label_res3Num->show();
    ui->label_res4Num->show();
    ui->label_res3Num->clear();
    ui->label_res4Num->clear();


}


void MainWindow::on_pushButton_solve_clicked()
{
    if (ui->radioButton_direct->isChecked())
    {
        bool flag;
        double  a_x, a_y, lenght, directAngle_grad, directAngle_min, directAngle_sec;
        a_x = ui->lineEdit_coordAx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            QMessageBox::warning(this,"Ошибка!", "Ошибка в координате Ax!", QMessageBox::Ok);
            return;
        }
        a_y = ui->lineEdit_coordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            QMessageBox::warning(this,"Ошибка!", "Ошибка в координате Ay!", QMessageBox::Ok);
            return;
        }
        lenght = ui->lineEdit_lenght->text().toDouble(&flag);
        if (!flag || lenght<0)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            QMessageBox::warning(this,"Ошибка!", "Ошибка в проложении!", QMessageBox::Ok);
            return;
        }
        directAngle_grad = ui->lineEdit_directAngle_grad->text().toDouble(&flag);
        if (!flag || directAngle_grad>360 || directAngle_grad<0)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            QMessageBox::warning(this,"Ошибка!","Ошибка в градусах дирекционного угла!",QMessageBox::Ok);
            return;
        }
        directAngle_min=ui->lineEdit_directAngle_min->text().toDouble(&flag);
        if (!flag || directAngle_min<0 || directAngle_min>=60)
        {
            if (directAngle_min<0 && directAngle_grad==0.0 && directAngle_min>-60)
            {}
            else
            {
                ui->label_res1Num->clear();
                ui->label_res2Num->clear();
                QMessageBox::warning(this,"Ошибка!","Ошибка в минутах дирекционного угла!",QMessageBox::Ok);
                return;
            }
        }
        directAngle_sec = ui->lineEdit_directAngle_sec->text().toDouble(&flag);
        if (!flag || directAngle_sec<0 || directAngle_sec>=60)
        {
            if (directAngle_min == 0.0 && directAngle_grad == 0.0 && directAngle_sec>-60 && directAngle_sec<0)
            {}
            else
            {
                ui->label_res1Num->clear();
                ui->label_res2Num->clear();
                QMessageBox::warning(this,"Ошибка!","Ошибка в секундах дирекционного угла!",QMessageBox::Ok);
                return;
            }
        }
        directAngle_grad = directAngle_grad + directAngle_min/60 + directAngle_sec/3600;
        double d_x,d_y, b_x, b_y;
        if(fmod(directAngle_grad,90.0)==0 && !(fmod(directAngle_grad,180.0)==0))
            d_x=0;
        else
        {
            d_x=lenght*(cos((directAngle_grad)/180*M_PI));
            if (qIsInf(d_x))
            {
                ui->label_res1Num->clear();
                ui->label_res2Num->clear();
                QMessageBox::warning(this,"Ошибка!","Ошибка переполнения!",QMessageBox::Ok);
            }
            else
            {
                b_x = a_x + d_x;
                ui->label_res1Num->setNum(b_x);
            }
        }

        if(fmod(directAngle_grad,180.0)==0)
            d_y=0;
        else
        {
            d_y=lenght*(sin((directAngle_grad)/180*M_PI));
            if (qIsInf(d_y))
            {
                ui->label_res1Num->clear();
                ui->label_res2Num->clear();
                QMessageBox::warning(this,"Ошибка!","Ошибка переполнения!",QMessageBox::Ok);
            }
            else
            {
                b_y = a_y + d_y;
                ui->label_res2Num->setNum(b_y);
            }
        }
    }
    if (ui->radioButton_inversive->isChecked())
    {
        bool flag;
        double a_x, a_y, b_x, b_y, directAngle_cos;
        a_x = ui->lineEdit_coordAx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            QMessageBox::warning(this,"Ошибка!","Ошибка в кооординате Ax!",QMessageBox::Ok);
            return;
        }
        a_y = ui->lineEdit_coordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            QMessageBox::warning(this,"Ошибка!","Ошибка в кооординате Ay!",QMessageBox::Ok);
            return;
        }
        b_x = ui->lineEdit_lenght->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Bx",QMessageBox::Ok);
            return;
        }
        b_y = ui->lineEdit_height->text().toDouble(&flag);
        if (!flag)
        {
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате By",QMessageBox::Ok);
            return;
        }
        double lenght, d_x = b_x - a_x, d_y = b_y - a_y, directAngle_grad = 0, directAngle_min, directAngle_sec;
        lenght = sqrt(pow(d_x,2) + pow(d_y,2));
        if (qIsInf(lenght))
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            return;
        }
        else
        {
            ui->label_res4Num->setNum(lenght);
        }
        directAngle_cos = (d_x)/lenght;
        //ниже для проверки на табличных значениях
        //      cosalpha=0;
        //      dx=1;
        //      dy=1;
        if(d_x>0 && d_y>0)
            directAngle_grad = (acos(directAngle_cos)*180)/M_PI;
        if(d_x<0 && d_y>0)
            directAngle_grad = 180-(acos(directAngle_cos)*180)/M_PI;
        if(d_x<0 && d_y<0)
            directAngle_grad = 270-(acos(directAngle_cos)*180)/M_PI;
        if(d_x>0 && d_y<0)
            directAngle_grad = 360-(acos(directAngle_cos)*180)/M_PI;
        if (qIsInf(directAngle_grad))
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            return;
        }
        else
        {
            double ost = directAngle_grad;
            directAngle_grad = floor(directAngle_grad);
            ost = ost-directAngle_grad;
            directAngle_min = ost*60;
            directAngle_sec = round((directAngle_min-floor(directAngle_min))*60);
            directAngle_min = floor(directAngle_min);
            if (directAngle_min<0 && directAngle_sec>0)
            {
                directAngle_min = directAngle_min*(-1);
                directAngle_grad = directAngle_grad*(-1);
            }
            if (directAngle_sec<0 && directAngle_min>0)
            {
                directAngle_sec = directAngle_sec*(-1);
                directAngle_grad = directAngle_grad*(-1);
            }
            if (directAngle_min<0 && directAngle_sec<0)
            {
                directAngle_min = directAngle_min*(-1);
                directAngle_sec = directAngle_sec*(-1);
            }
            ui->label_res1Num->setNum(directAngle_grad);
            ui->label_res2Num->setNum(directAngle_min);
            ui->label_res3Num->setNum(round(directAngle_sec));
        }
    }
}

