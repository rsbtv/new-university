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
    ui->label_angleType->clear();
    ui->label_angleType->hide();
    ui->label_resH->clear();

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


    ui->label_resH->hide();

    //убираем результат из обратной с высотами
    ui->label_angleType_2->hide();
    ui->label_inclGrad_res->hide();
    ui->label_inclGrad_resNum->hide();
    ui->label_inclMin_res->hide();
    ui->label_inclMin_resNum->hide();
    ui->label_inclSec_resNum->hide();
    ui->label_inclSec_res->hide();
    ui->label_Ha->hide();
    ui->label_HaNum->hide();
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
    ui->label_angleType->show();
    ui->label_angleType->setText("Дирекционный угол");
    ui->label_res1->setText("Градусы:");
    ui->label_res2->setText("Минуты:");
    ui->label_res3->setText("Секунды:");
    ui->label_res4->setText("Проложение (в метрах):");
    ui->label_res3->show();
    ui->label_res4->show();
    ui->label_res3Num->show();
    ui->label_res4Num->show();
    ui->label_res3Num->clear();
    ui->label_res4Num->clear();

    //очищаеми лейблы из прямой задачи
    ui->lineEdit_coordAx->clear();
    ui->lineEdit_coordAy->clear();
    ui->lineEdit_lenght->clear();
    ui->lineEdit_height->clear();

    ui->label_resH->hide();

    //убираем результат из обратной с высотами
    ui->label_angleType_2->hide();
    ui->label_inclGrad_res->hide();
    ui->label_inclGrad_resNum->hide();
    ui->label_inclMin_res->hide();
    ui->label_inclMin_resNum->hide();
    ui->label_inclSec_resNum->hide();
    ui->label_inclSec_res->hide();
    ui->label_Ha->hide();
    ui->label_HaNum->hide();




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
            QMessageBox::warning(this,"Внимание!", "Ошибка в координате Ax!", QMessageBox::Ok);
            return;
        }
        a_y = ui->lineEdit_coordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            QMessageBox::warning(this,"Внимание!", "Ошибка в координате Ay!", QMessageBox::Ok);
            return;
        }
        lenght = ui->lineEdit_lenght->text().toDouble(&flag);
        if (!flag || lenght<0)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            QMessageBox::warning(this,"Внимание!", "Ошибка в проложении!", QMessageBox::Ok);
            return;
        }
        directAngle_grad = ui->lineEdit_directAngle_grad->text().toDouble(&flag);
        if (!flag || directAngle_grad>360 || directAngle_grad<0)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            QMessageBox::warning(this,"Внимание!","Ошибка в градусах дирекционного угла!",QMessageBox::Ok);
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
                QMessageBox::warning(this,"Внимание!!","Ошибка в минутах дирекционного угла!",QMessageBox::Ok);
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
                QMessageBox::warning(this,"Внимание!!","Ошибка в секундах дирекционного угла!",QMessageBox::Ok);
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
                QMessageBox::warning(this,"Внимание!!","Ошибка переполнения!",QMessageBox::Ok);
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
                QMessageBox::warning(this,"Внимание!!","Ошибка переполнения!",QMessageBox::Ok);
            }
            else
            {
                b_y = a_y + d_y;
                ui->label_res2Num->setNum(b_y);
                ui->label_angleType->setText("Дирекционный угол");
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
            QMessageBox::warning(this,"Внимание!!","Ошибка в кооординате Ax!",QMessageBox::Ok);
            return;
        }
        a_y = ui->lineEdit_coordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            QMessageBox::warning(this,"Внимание!!","Ошибка в кооординате Ay!",QMessageBox::Ok);
            return;
        }
        b_x = ui->lineEdit_lenght->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            QMessageBox::warning(this,"Внимание!","Ошибка в кооординате Bx!",QMessageBox::Ok);
            return;
        }
        b_y = ui->lineEdit_height->text().toDouble(&flag);
        if (!flag)
        {
            QMessageBox::warning(this,"Внимание!","Ошибка в кооординате By!",QMessageBox::Ok);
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
            QMessageBox::warning(this,"Внимание!","Ошибка переполнения!",QMessageBox::Ok);
            return;
        }
        else
        {
            ui->label_res4Num->setNum(lenght);
        }
        directAngle_cos = (d_x)/lenght;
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
            QMessageBox::warning(this,"Внимание!","Ошибка переполнения!",QMessageBox::Ok);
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
            QString directAngle_grad_txt;
            QString directAngle_min_txt;
            QString directAngle_sec_txt;

            directAngle_grad_txt.setNum(directAngle_grad);
            directAngle_min_txt.setNum(directAngle_min);
            directAngle_sec_txt.setNum(directAngle_sec);
            ui->label_res1Num->setText(directAngle_grad_txt + "°")  ;
            ui->label_res2Num->setText(directAngle_min_txt + "'");
            ui->label_res3Num->setText(directAngle_sec_txt + "'' ");
        }
    }
    if (ui->radioButton_directHeight->isChecked())
    {
        bool flag;
        double lenght, x, y, directAngle_grad, directAngle_sec, directAngle_min, inclAngle_grad, inclAngle_min, inclAngle_sec, Ha, Hb, l_ab; //введение проложения, координат Ax Ay,
        //градусов минут секунд дирекционного угла, угла наклона, высота точки A, B и расстояния между ними
        x=ui->lineEdit_coordAx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Ax",QMessageBox::Ok);
            return;
        }
        y=ui->lineEdit_coordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Ay",QMessageBox::Ok);
            return;
        }
        lenght=ui->lineEdit_lenght->text().toDouble(&flag);
        if (!flag || lenght<0)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в проложении",QMessageBox::Ok);
            return;
        }
        directAngle_grad=ui->lineEdit_directAngle_grad->text().toDouble(&flag);
        if (!flag || directAngle_grad>360 || directAngle_grad<0)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в градусах дирекционного угла",QMessageBox::Ok);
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
                ui->label_res3Num->clear();
                ui->label_resH->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка в минутах дирекционного угла",QMessageBox::Ok);
                return;
            }
        }
        directAngle_sec=ui->lineEdit_directAngle_sec->text().toDouble(&flag);
        if (!flag || directAngle_sec<0 || directAngle_sec>=60)
        {
            if (directAngle_min==0.0 && directAngle_grad==0.0 && directAngle_sec>-60 && directAngle_sec<0)
            {}
            else
            {
                ui->label_res1Num->clear();
                ui->label_res2Num->clear();
                ui->label_res3Num->clear();
                ui->label_resH->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка в секундах дирекционного угла",QMessageBox::Ok);
                return;
            }
        }
        inclAngle_grad=ui->lineEdit_inclGrad->text().toDouble(&flag);
        if (!flag || inclAngle_grad<0 || inclAngle_grad>90)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в градусах угла наклона",QMessageBox::Ok);
            return;
        }
        inclAngle_min=ui->lineEdit_inclMin->text().toDouble(&flag);
        if (!flag || inclAngle_min<0 || inclAngle_min>=60)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в минутах угла наклона",QMessageBox::Ok);
            return;
        }
        inclAngle_sec=ui->lineEdit_inclSec->text().toDouble(&flag);
        if (!flag || inclAngle_sec<0 || inclAngle_sec>=60)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в секундах угла наклона",QMessageBox::Ok);
            return;
        }
        Ha=ui->lineEdit_height->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в высоте точки A",QMessageBox::Ok);
            return;
        }
        inclAngle_grad=inclAngle_grad+inclAngle_min/60+inclAngle_sec/3600;
        directAngle_grad=directAngle_grad+directAngle_min/60+directAngle_sec/3600;
        double dx,dy, x_new, y_new;
        if(fmod(directAngle_grad,90.0)==0 && !(fmod(directAngle_grad,180.0)==0))
            dx=0;
        else
        {
            dx=lenght*(cos((directAngle_grad)/180*M_PI));
            if (qIsInf(dx))
            {
                ui->label_res1Num->clear();
                ui->label_res2Num->clear();
                ui->label_res3Num->clear();
                ui->label_resH->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            }
            else
            {
                x_new=x+dx;;
                ui->label_res1Num->setNum(x_new);;
            }
        }
        if(fmod(directAngle_grad,180.0)==0)
            dy=0;
        else
        {
            dy=lenght*(sin((directAngle_grad)/180*M_PI));
            if (qIsInf(dy))
            {
                ui->label_res1Num->clear();
                ui->label_res2Num->clear();
                ui->label_res3Num->clear();
                ui->label_resH->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            }
            else
            {
                y_new=y+dy;
                ui->label_res2Num->setNum(y_new);
            }
        }

        l_ab=lenght/(cos(inclAngle_grad*(M_PI/180)));
        if (qIsInf(l_ab))
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
        }
        else
        {
            ui->label_resH->setNum(l_ab);
        }
        Hb=Ha+sin(inclAngle_grad*(M_PI/180))*l_ab;
        if ((Hb-Ha)<l_ab)
        {
            ui->label_res3Num->setNum(Hb);
        }
        else
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_resH->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: введены невозможные значения",QMessageBox::Ok);
        }

    }
    if (ui->radioButton_inversiveHeight->isChecked())
    {
        bool flag;
        double Ax, Ay, Bx, By, cosalpha, Hb, Lab;
        Ax=ui->lineEdit_coordAx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();

            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Ax",QMessageBox::Ok);
            return;
        }
        Ay=ui->lineEdit_coordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Ay",QMessageBox::Ok);
            return;
        }
        Bx=ui->lineEdit_lenght->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Bx",QMessageBox::Ok);
            return;
        }
        By=ui->lineEdit_height->text().toDouble(&flag);
        if (!flag)
        {
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате By",QMessageBox::Ok);
            return;
        }
        Hb=ui->lineEdit_directAngle_grad->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в высоте точки B",QMessageBox::Ok);
            return;
        }
        Lab=ui->lineEdit_directAngle_min->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в высоте точки B",QMessageBox::Ok);
            return;
        }
        double lenght, dx=Bx-Ax, dy=By-Ay, alpha=0, minA,secA, beta=0 , minB , secB, cosBeta;
        lenght=sqrt(pow(dx,2)+pow(dy,2));
        if (qIsInf(lenght))
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            return;
        }
        else
        {
            ui->label_res4Num->setNum(lenght);
        }
        cosalpha=(dx)/lenght;
        //ниже для проверки на табличных значениях
        //      cosalpha=0;
        //      dx=1;
        //      dy=1;
        if(dx>0 && dy>0)
            alpha=(acos(cosalpha)*180)/M_PI;
        if(dx<0 && dy>0)
            alpha=180-(acos(cosalpha)*180)/M_PI;
        if(dx<0 && dy<0)
            alpha=270-(acos(cosalpha)*180)/M_PI;
        if(dx>0 && dy<0)
            alpha=360-(acos(cosalpha)*180)/M_PI;
        if (qIsInf(alpha))
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            return;
        }
        else
        {
            double ost=alpha;
            alpha=floor(alpha);
            ost=ost-alpha;
            minA=ost*60;
            secA=round((minA-floor(minA))*60);
            minA=floor(minA);
            if (minA<0 && secA>0)
            {
                minA=minA*(-1);
                alpha=alpha*(-1);
            }
            if (secA<0 && minA>0)
            {
                secA=secA*(-1);
                alpha=alpha*(-1);
            }
            if (minA<0 && secA<0)
            {
                minA=minA*(-1);
                secA=secA*(-1);
            }
            ui->label_res1Num->setNum(alpha);
            ui->label_res2Num->setNum(minA);
            ui->label_res3Num->setNum(secA);
        }

        cosBeta=cos(lenght/Lab*(M_PI/180));
        if (!(cosBeta>=1) || !(cosBeta<0))
        {
            beta=(acos(cosBeta)*180)/M_PI;
        }
        else
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: Введены невозможные значения",QMessageBox::Ok);
            return;
        }
        if (qIsInf(beta))
        {
            ui->label_res1Num->clear();
            ui->label_res2Num->clear();
            ui->label_res3Num->clear();
            ui->label_res4Num->clear();
            ui->label_inclGrad_resNum->clear();
            ui->label_inclMin_resNum->clear();
            ui->label_inclSec_resNum->clear();
            ui->label_HaNum->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            return;
        }
        else
        {
            double ost1=beta;
            beta=floor(beta);
            ost1=ost1-beta;
            minB=ost1*60;
            secB=round((minB-floor(minB))*60);
            minB=floor(minB);
            ui->label_inclGrad_resNum->setNum(beta);
            ui->label_inclMin_resNum->setNum(minB);
            ui->label_inclSec_resNum->setNum(secB);
        }


    }
}


void MainWindow::on_pushButton_clicked() //очищаем
{
    ui->lineEdit_coordAx->clear();
    ui->lineEdit_coordAy->clear();
    ui->lineEdit_lenght->clear();
    ui->lineEdit_height->clear();
    ui->lineEdit_directAngle_min->clear();
    ui->lineEdit_directAngle_sec->clear();
    ui->lineEdit_directAngle_grad->clear();
    ui->lineEdit_inclGrad->clear();
    ui->lineEdit_inclMin->clear();
    ui->lineEdit_inclSec->clear();
}

void MainWindow::on_radioButton_directHeight_clicked() //прямая геодезическая задача с высотами
{
    //показываем лейблы дано с наклоном
    ui->label_inclAngle->show();
    ui->label_inclGrad->show();
    ui->label_inclMin->show();
    ui->label_inclSec->show();
    ui->lineEdit_inclGrad->show();
    ui->lineEdit_inclMin->show();
    ui->lineEdit_inclSec->show();

    //прячем и очищаем лейблы решения
    ui->label_res3->show();
    ui->label_res4->show();
    ui->label_res3Num->clear();
    ui->label_res4Num->clear();
    ui->label_res3Num->show();
    ui->label_res4Num->show();

    ui->label_resH->show();
    ui->label_res4->hide();
    ui->label_angleType->clear();
    ui->label_angleType->hide();

    //вписываем решение
    ui->label_res1->setText("Координаты Bx (в метрах):");
    ui->label_res1Num->clear();
    ui->label_res2->setText("Координаты By (в метрах):");
    ui->label_res2Num->clear();
    ui->label_res3->setText("Высота точки B (в метрах):");
    ui->label_res3Num->clear();
    ui->label_res4Num->setText("Расстояние между A и B (в метрах):");
    ui->label_resH->clear();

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

    //убираем результат из обратной с высотами
    ui->label_angleType_2->hide();
    ui->label_inclGrad_res->hide();
    ui->label_inclGrad_resNum->hide();
    ui->label_inclMin_res->hide();
    ui->label_inclMin_resNum->hide();
    ui->label_inclSec_resNum->hide();
    ui->label_inclSec_res->hide();
    ui->label_Ha->hide();
    ui->label_HaNum->hide();
}


void MainWindow::on_radioButton_inversiveHeight_clicked()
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
    ui->label_angleType->show();
    ui->label_angleType->setText("Дирекционный угол");
    ui->label_res1->setText("Градусы:");
    ui->label_res2->setText("Минуты:");
    ui->label_res3->setText("Секунды:");
    ui->label_res4->setText("Проложение (в метрах):");
    ui->label_res3->show();
    ui->label_res4->show();
    ui->label_res3Num->show();
    ui->label_res4Num->show();
    ui->label_res3Num->clear();
    ui->label_res4Num->clear();



    //очищаеми лейблы из прямой задачи
    ui->lineEdit_coordAx->clear();
    ui->lineEdit_coordAy->clear();
    ui->lineEdit_lenght->clear();
    ui->lineEdit_height->clear();

    ui->label_resH->hide();

    //вписываем результат для обратной с высотами
    ui->label_angleType_2->show();
    ui->label_angleType_2->setText("Угол наклона");
    ui->label_inclGrad_res->show();
    ui->label_inclGrad_res->setText("Градусы:");
    ui->label_inclMin_res->show();
    ui->label_inclMin_res->setText("Минуты:");
    ui->label_inclSec_res->show();
    ui->label_inclSec_res->setText("Секунды:");
    ui->label_Ha->show();
    ui->label_Ha->setText("Высота точки A:");

    ui->label_inclGrad_resNum->show();
    ui->label_inclMin_resNum->show();
    ui->label_inclSec_resNum->show();
    ui->label_HaNum->show();

    ui->label_inclGrad_resNum->clear();
    ui->label_inclMin_resNum->clear();
    ui->label_inclSec_resNum->clear();
    ui->label_HaNum->clear();

    //убираем параметры из других задач и меняем на новые
    ui->label_directAngle->hide();
    ui->label_directAngle_grad->show();
    ui->label_directAngle_min->show();
    ui->lineEdit_directAngle_grad->show();
    ui->lineEdit_directAngle_min->show();
    ui->label_directAngle_min->show();
    ui->label_directAngle_grad->setText("Высота точки A:");
    ui->label_directAngle_min->setText("Расстояние между A и B:");
}

