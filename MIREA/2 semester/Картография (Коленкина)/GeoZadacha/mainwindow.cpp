#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)//конструктор
{
    ui->setupUi(this);
    ui->radioButton_pryam->click();
}

MainWindow::~MainWindow()//деструктор
{
    delete ui;
}

void MainWindow::on_radioButton_pryam_clicked()//прямая задача
{
    ui->lineEdit_cordAx->clear();
    ui->lineEdit_cordAy->clear();
    ui->label_proloj->show();
    ui->lineEdit_proloj->clear();
    ui->lineEdit_proloj->show();
    ui->label_ugol->show();
    ui->label_grad_cordBx->setText("Градусы");
    ui->lineEdit_gr_cordBx->clear();
    ui->label_min_cordBy->setText("Минуты");
    ui->lineEdit_min_cordBy->clear();
    ui->label_sec->show();
    ui->lineEdit_sec->show();
    ui->label_res1->setText("Координаты Bx(в метр.):");
    ui->label_res2->setText("Координаты By(в метр.):");
    ui->label_res3->hide();
    ui->label_res4->hide();
    ui->label_res11->clear();
    ui->label_res22->clear();
    ui->label_res33->clear();
    ui->label_res44->clear();
    ui->label_ugolNacl->hide();
    ui->label_gradNacl->hide();
    ui->lineEdit_gradNacl->clear();
    ui->lineEdit_gradNacl->hide();
    ui->label_minNacl->hide();
    ui->lineEdit_minNacl->clear();
    ui->lineEdit_minNacl->hide();
    ui->label_secNacl->hide();
    ui->lineEdit_secNacl->clear();
    ui->lineEdit_secNacl->hide();
    ui->label_hA->hide();
    ui->lineEdit_hA->clear();
    ui->lineEdit_hA->hide();
    ui->label_res5->hide();
    ui->label_res6->hide();
    ui->label_res7->hide();
    ui->label_res8->hide();
    ui->label_res55->clear();
    ui->label_res66->clear();
    ui->label_res77->clear();
    ui->label_res88->clear();

}

void MainWindow::on_radioButton_obr_clicked()//обратная задача
{
    ui->lineEdit_cordAx->clear();
    ui->lineEdit_cordAy->clear();
    ui->label_proloj->hide();
    ui->lineEdit_proloj->hide();
    ui->label_ugol->hide();
    ui->label_grad_cordBx->setText("Координаты Bx(в метр.)");
    ui->lineEdit_gr_cordBx->clear();
    ui->label_min_cordBy->setText("Координаты By(в метр.)");
    ui->lineEdit_min_cordBy->clear();
    ui->label_sec->hide();
    ui->lineEdit_sec->hide();
    ui->label_res1->setText("Градусы:");
    ui->label_res2->setText("Минуты:");
    ui->label_res3->setText("Секунды:");
    ui->label_res4->setText("Проложение:");
    ui->label_res3->show();
    ui->label_res4->show();
    ui->label_res11->clear();
    ui->label_res22->clear();
    ui->label_res33->clear();
    ui->label_res44->clear();
    ui->label_ugolNacl->hide();
    ui->label_gradNacl->hide();
    ui->lineEdit_gradNacl->clear();
    ui->lineEdit_gradNacl->hide();
    ui->label_minNacl->hide();
    ui->lineEdit_minNacl->clear();
    ui->lineEdit_minNacl->hide();
    ui->label_secNacl->hide();
    ui->lineEdit_secNacl->clear();
    ui->lineEdit_secNacl->hide();
    ui->label_hA->hide();
    ui->lineEdit_hA->clear();
    ui->lineEdit_hA->hide();
    ui->label_res5->hide();
    ui->label_res6->hide();
    ui->label_res7->hide();
    ui->label_res8->hide();
    ui->label_res55->clear();
    ui->label_res66->clear();
    ui->label_res77->clear();
    ui->label_res88->clear();
}
void MainWindow::on_radioButton_pryamH_clicked()
{
    ui->lineEdit_cordAx->clear();
    ui->lineEdit_cordAy->clear();
    ui->label_proloj->show();
    ui->lineEdit_proloj->clear();
    ui->lineEdit_proloj->show();
    ui->label_ugol->show();
    ui->label_grad_cordBx->setText("Градусы");
    ui->lineEdit_gr_cordBx->clear();
    ui->label_min_cordBy->setText("Минуты");
    ui->lineEdit_min_cordBy->clear();
    ui->label_sec->show();
    ui->lineEdit_sec->show();
    ui->label_res1->setText("Координаты Bx(в метр.):");
    ui->label_res2->setText("Координаты By(в метр.):");
    ui->label_res3->setText("Высота точки B(в метр.):");
    ui->label_res4->setText("Расстояние между точками A и B(в метр.):");
    ui->label_res3->show();
    ui->label_res4->show();
    ui->label_res11->clear();
    ui->label_res22->clear();
    ui->label_res33->clear();
    ui->label_res44->clear();
    ui->label_ugolNacl->show();
    ui->label_gradNacl->setText("Градусы");
    ui->label_gradNacl->show();
    ui->lineEdit_gradNacl->clear();
    ui->lineEdit_gradNacl->show();
    ui->label_minNacl->setText("Минуты");
    ui->label_minNacl->show();
    ui->lineEdit_minNacl->clear();
    ui->lineEdit_minNacl->show();
    ui->label_secNacl->show();
    ui->lineEdit_secNacl->clear();
    ui->lineEdit_secNacl->show();
    ui->label_hA->show();
    ui->lineEdit_hA->clear();
    ui->lineEdit_hA->show();
    ui->label_res5->hide();
    ui->label_res6->hide();
    ui->label_res7->hide();
    ui->label_res8->hide();
    ui->label_res55->clear();
    ui->label_res66->clear();
    ui->label_res77->clear();
    ui->label_res88->clear();
}
void MainWindow::on_radioButton_obrH_clicked()
{
    ui->lineEdit_cordAx->clear();
    ui->lineEdit_cordAy->clear();
    ui->label_proloj->hide();
    ui->lineEdit_proloj->hide();
    ui->label_ugol->hide();
    ui->label_grad_cordBx->setText("Координаты Bx(в метр.)");
    ui->lineEdit_gr_cordBx->clear();
    ui->label_min_cordBy->setText("Координаты By(в метр.)");
    ui->lineEdit_min_cordBy->clear();
    ui->label_sec->hide();
    ui->lineEdit_sec->hide();
    ui->label_res1->setText("Градусы(дир.уг.):");
    ui->label_res2->setText("Минуты(дир.уг.):");
    ui->label_res3->setText("Секунды(дир.уг.):");
    ui->label_res4->setText("Проложение:");
    ui->label_res3->show();
    ui->label_res4->show();
    ui->label_res11->clear();
    ui->label_res22->clear();
    ui->label_res33->clear();
    ui->label_res44->clear();
    ui->label_ugolNacl->hide();
    ui->label_gradNacl->setText("Высота точки B(в метр.)");
    ui->label_gradNacl->show();
    ui->lineEdit_gradNacl->clear();
    ui->lineEdit_gradNacl->show();
    ui->label_minNacl->setText("Расстояние A-B(в метр.)");
    ui->label_minNacl->show();
    ui->lineEdit_minNacl->clear();
    ui->lineEdit_minNacl->show();
    ui->label_secNacl->hide();
    ui->lineEdit_secNacl->clear();
    ui->lineEdit_secNacl->hide();
    ui->label_hA->hide();
    ui->lineEdit_hA->clear();
    ui->lineEdit_hA->hide();
    ui->label_res5->show();
    ui->label_res6->show();
    ui->label_res7->show();
    ui->label_res8->show();
    ui->label_res55->clear();
    ui->label_res66->clear();
    ui->label_res77->clear();
    ui->label_res88->clear();

}

void MainWindow::on_pushButton_res_clicked()//решение
{
    if(ui->radioButton_pryam->isChecked())//прямая задача
    {
        bool flag;
        double prol, x, y, alpha, alpha_sec, alpha_min;
        x=ui->lineEdit_cordAx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате x",QMessageBox::Ok);
            return;
        }
        y=ui->lineEdit_cordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате y",QMessageBox::Ok);
            return;
        }
        prol=ui->lineEdit_proloj->text().toDouble(&flag);
        if (!flag || prol<0)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в проложении",QMessageBox::Ok);
            return;
        }
        alpha=ui->lineEdit_gr_cordBx->text().toDouble(&flag);
        if (!flag || alpha>360 || alpha<0)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в градусах дирекционного угла",QMessageBox::Ok);
            return;
        }
        alpha_min=ui->lineEdit_min_cordBy->text().toDouble(&flag);
        if (!flag || alpha_min<0 || alpha_min>=60)
        {
            if (alpha_min<0 && alpha==0.0 && alpha_min>-60)
            {}
            else
            {
                ui->label_res11->clear();
                ui->label_res22->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка в минутах дирекционного угла",QMessageBox::Ok);
                return;
            }
        }
        alpha_sec=ui->lineEdit_sec->text().toDouble(&flag);
        if (!flag || alpha_sec<0 || alpha_sec>=60)
        {
            if (alpha_min==0.0 && alpha==0.0 && alpha_sec>-60 && alpha_sec<0)
            {}
            else
            {
                ui->label_res11->clear();
                ui->label_res22->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка в секундах дирекционного угла",QMessageBox::Ok);
                return;
            }
        }
        alpha=alpha+alpha_min/60+alpha_sec/3600;
        double dx,dy, x_new, y_new;
        if(fmod(alpha,90.0)==0 && !(fmod(alpha,180.0)==0))
            dx=0;
        else
        {
            dx=prol*(cos((alpha)/180*M_PI));
            if (qIsInf(dx))
            {
                ui->label_res11->clear();
                ui->label_res22->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            }
            else
            {
                x_new=x+dx;;
                ui->label_res11->setNum(x_new);;
            }
        }
        if(fmod(alpha,180.0)==0)
            dy=0;
        else
        {
            dy=prol*(sin((alpha)/180*M_PI));
            if (qIsInf(dy))
            {
                ui->label_res11->clear();
                ui->label_res22->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            }
            else
            {
                y_new=y+dy;
                ui->label_res22->setNum(y_new);
            }
        }
    }
    if(ui->radioButton_obr->isChecked())//обратная задача
    {
        bool flag;
        double Ax, Ay, Bx, By, cosalpha;
        Ax=ui->lineEdit_cordAx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Ax",QMessageBox::Ok);
            return;
        }
        Ay=ui->lineEdit_cordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Ay",QMessageBox::Ok);
            return;
        }
        Bx=ui->lineEdit_gr_cordBx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Bx",QMessageBox::Ok);
            return;
        }
        By=ui->lineEdit_min_cordBy->text().toDouble(&flag);
        if (!flag)
        {
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате By",QMessageBox::Ok);
            return;
        }
        double proloj, dx=Bx-Ax, dy=By-Ay, alpha=0, min,sec;
        proloj=sqrt(pow(dx,2)+pow(dy,2));
        if (qIsInf(proloj))
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            return;
        }
        else
        {
            ui->label_res44->setNum(proloj);
        }
        cosalpha=(dx)/proloj;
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
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            return;
        }
        else
        {
            double ost=alpha;
            alpha=floor(alpha);
            ost=ost-alpha;
            min=ost*60;
            sec=round((min-floor(min))*60);
            min=floor(min);
            if (min<0 && sec>0)
            {
                min=min*(-1);
                alpha=alpha*(-1);
            }
            if (sec<0 && min>0)
            {
                sec=sec*(-1);
                alpha=alpha*(-1);
            }
            if (min<0 && sec<0)
            {
                min=min*(-1);
                sec=sec*(-1);
            }
            ui->label_res11->setNum(alpha);
            ui->label_res22->setNum(min);
            ui->label_res33->setNum(round(sec));
        }
    }
    if (ui->radioButton_pryamH->isChecked())//прямая задача с высотами
    {
        bool flag;
        double prol, x, y, alpha, alpha_sec, alpha_min, beta, beta_min, beta_sec, Ha, Hb, Lab;
        x=ui->lineEdit_cordAx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате x",QMessageBox::Ok);
            return;
        }
        y=ui->lineEdit_cordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате y",QMessageBox::Ok);
            return;
        }
        prol=ui->lineEdit_proloj->text().toDouble(&flag);
        if (!flag || prol<0)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в проложении",QMessageBox::Ok);
            return;
        }
        alpha=ui->lineEdit_gr_cordBx->text().toDouble(&flag);
        if (!flag || alpha>360 || alpha<0)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в градусах дирекционного угла",QMessageBox::Ok);
            return;
        }
        alpha_min=ui->lineEdit_min_cordBy->text().toDouble(&flag);
        if (!flag || alpha_min<0 || alpha_min>=60)
        {
            if (alpha_min<0 && alpha==0.0 && alpha_min>-60)
            {}
            else
            {
                ui->label_res11->clear();
                ui->label_res22->clear();
                ui->label_res33->clear();
                ui->label_res44->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка в минутах дирекционного угла",QMessageBox::Ok);
                return;
            }
        }
        alpha_sec=ui->lineEdit_sec->text().toDouble(&flag);
        if (!flag || alpha_sec<0 || alpha_sec>=60)
        {
            if (alpha_min==0.0 && alpha==0.0 && alpha_sec>-60 && alpha_sec<0)
            {}
            else
            {
                ui->label_res11->clear();
                ui->label_res22->clear();
                ui->label_res33->clear();
                ui->label_res44->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка в секундах дирекционного угла",QMessageBox::Ok);
                return;
            }
        }
        beta=ui->lineEdit_gradNacl->text().toDouble(&flag);
        if (!flag || beta<0 || beta>90)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в градусах угла наклона",QMessageBox::Ok);
            return;
        }
        beta_min=ui->lineEdit_minNacl->text().toDouble(&flag);
        if (!flag || beta_min<0 || beta_min>=60)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в минутах угла наклона",QMessageBox::Ok);
            return;
        }
        beta_sec=ui->lineEdit_secNacl->text().toDouble(&flag);
        if (!flag || beta_sec<0 || beta_sec>=60)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в секундах угла наклона",QMessageBox::Ok);
            return;
        }
        Ha=ui->lineEdit_hA->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в высоте точки A",QMessageBox::Ok);
            return;
        }
        beta=beta+beta_min/60+beta_sec/3600;







        alpha=alpha+alpha_min/60+alpha_sec/3600;
        double dx,dy, x_new, y_new;
        if(fmod(alpha,90.0)==0 && !(fmod(alpha,180.0)==0))
            dx=0;
        else
        {
            dx=prol*(cos((alpha)/180*M_PI));
            if (qIsInf(dx))
            {
                ui->label_res11->clear();
                ui->label_res22->clear();
                ui->label_res33->clear();
                ui->label_res44->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            }
            else
            {
                x_new=x+dx;;
                ui->label_res11->setNum(x_new);;
            }
        }
        if(fmod(alpha,180.0)==0)
            dy=0;
        else
        {
            dy=prol*(sin((alpha)/180*M_PI));
            if (qIsInf(dy))
            {
                ui->label_res11->clear();
                ui->label_res22->clear();
                ui->label_res33->clear();
                ui->label_res44->clear();
                QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            }
            else
            {
                y_new=y+dy;
                ui->label_res22->setNum(y_new);
            }
        }

        Lab=prol/(cos(beta*(M_PI/180)));
        if (qIsInf(Lab))
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
        }
        else
        {
            ui->label_res44->setNum(Lab);
        }
        Hb=Ha+sin(beta*(M_PI/180))*Lab;
        if ((Hb-Ha)<Lab)
        {
            ui->label_res33->setNum(Hb);
        }
        else
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: введены невозможные значения",QMessageBox::Ok);
        }

    }
    if (ui->radioButton_obrH->isChecked())//обратная задача с высотами
    {
        bool flag;
        double Ax, Ay, Bx, By, cosalpha, Hb, Lab;
        Ax=ui->lineEdit_cordAx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();

            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Ax",QMessageBox::Ok);
            return;
        }
        Ay=ui->lineEdit_cordAy->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Ay",QMessageBox::Ok);
            return;
        }
        Bx=ui->lineEdit_gr_cordBx->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате Bx",QMessageBox::Ok);
            return;
        }
        By=ui->lineEdit_min_cordBy->text().toDouble(&flag);
        if (!flag)
        {
            QMessageBox::warning(this,"Ошибка","Ошибка в кооординате By",QMessageBox::Ok);
            return;
        }
        Hb=ui->lineEdit_gradNacl->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в высоте точки B",QMessageBox::Ok);
            return;
        }
        Lab=ui->lineEdit_minNacl->text().toDouble(&flag);
        if (!flag)
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка в высоте точки B",QMessageBox::Ok);
            return;
        }
        double proloj, dx=Bx-Ax, dy=By-Ay, alpha=0, minA,secA, beta=0 , minB , secB, cosBeta;
        proloj=sqrt(pow(dx,2)+pow(dy,2));
        if (qIsInf(proloj))
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: переполнение",QMessageBox::Ok);
            return;
        }
        else
        {
            ui->label_res44->setNum(proloj);
        }
        cosalpha=(dx)/proloj;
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
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();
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
            ui->label_res11->setNum(alpha);
            ui->label_res22->setNum(minA);
            ui->label_res33->setNum(secA);
        }

        cosBeta=cos(proloj/Lab*(M_PI/180));
        if (!(cosBeta>=1) || !(cosBeta<0))
        {
            beta=(acos(cosBeta)*180)/M_PI;
        }
        else
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();
            QMessageBox::warning(this,"Ошибка","Ошибка: Введены невозможные значения",QMessageBox::Ok);
            return;
        }
        if (qIsInf(beta))
        {
            ui->label_res11->clear();
            ui->label_res22->clear();
            ui->label_res33->clear();
            ui->label_res44->clear();
            ui->label_res55->clear();
            ui->label_res66->clear();
            ui->label_res77->clear();
            ui->label_res88->clear();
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
            ui->label_res55->setNum(beta);
            ui->label_res66->setNum(minB);
            ui->label_res77->setNum(secB);
        }


    }
}




