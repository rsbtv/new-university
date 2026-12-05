#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent) ://конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setFixedSize(1000,1000);
    ui->lineEdit->hide();
    ui->pushButton_zvezd->hide();
}

MainWindow::~MainWindow()//деструктор
{
    delete ui;
}
void MainWindow::paintEvent(QPaintEvent *)//переопределённый обработчик рисования
{
    if (cl)
    {
        //Земля
        QPainter painter(this); //наш художник, привязанный к форме

        QBrush brush;
        brush.setColor(QColor(0,77,33));
        QPen pen; //будем формировать карандаш
        pen.setColor(QColor(0,77,33)); //цвет
        pen.setWidth(5);//толщина
        brush.setStyle(Qt::SolidPattern);//стиль для закрашивания
        //brush.setStyle(Qt::Nobrush);//стиль для очистки заливки
        //pen.setColor(Qt::transparent);//для прозрачной ручки

        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть

        painter.drawRect(0,1000,1000,-350);
        //Небо
        QLinearGradient gradient(QPointF(500, 500), QPointF(500, 150));
        gradient.setColorAt(1, QColor(14, 24, 36));
        gradient.setColorAt(0, QColor(0,0,77));
        pen.setColor(Qt::transparent);
        painter.setBrush(gradient);//Даём художнику кисть
        pen.setColor(Qt::transparent);
        //    brush.setColor(QColor(0,33,55));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(gradient);//Даём художнику кисть
        painter.drawRect(0,14,1000,650);
        //округ луны
        brush.setColor(QColor(255, 255, 255));
        pen.setColor(QColor(224,221,210));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть
        painter.drawEllipse(70,70, 120, 120);
        //    painter.drawEllipse(700,70, 120, 120); !!
        //луна + краторы
        //    brush.setColor(QColor(255, 255, 220));
        //    pen.setColor(QColor(255, 255, 209));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть
        //    painter.drawEllipse(80,80, 100, 100);
        brush.setColor(QColor(255, 255, 255));
        pen.setColor(QColor(224,221,210));
        pen.setWidth(2);
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть
        painter.drawEllipse(120, 80, 30, 30);
        painter.drawEllipse(160, 110, 10, 10);
        painter.drawEllipse(100, 130, 20, 20);
        //    painter.drawEllipse(750, 80, 30, 30);  !!
        //    painter.drawEllipse(730, 110, 10, 10); !!
        //    painter.drawEllipse(740, 130, 20, 20); !!
        pen.setWidth(5);

        //Дом передний план
        pen.setColor(QColor(53,56,46));
        brush.setColor(QColor(58,55,49));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть
        painter.drawRect(400,550,250,250);



        //дом стена правая
        static const QPointF points[4]=
        {
            QPointF(650, 801),//левый нижний
            QPointF(650,550),//левый верхний
            QPointF(700, 490),//правый верхний
            QPointF(700, 740) //правый нижний
        };
        painter.drawPolygon(points, 4);
        // дом крыша
        pen.setColor(QColor(54,30,7));
        brush.setColor(QColor(54,24,7));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть

        static const QPointF points2[3]=
        {
            QPointF(560, 350),//верхушка
            QPointF(650,550),//левый верхний
            QPointF(700, 490),//правый верхний
        };
        painter.drawPolygon(points2, 3);

        static const QPointF points3[3]=
        {
            QPointF(560, 350),//верхушка
            QPointF(650,550),//левый верхний
            QPointF(400, 550),//правый верхний
        };
        painter.drawPolygon(points3, 3);

        //окно
        pen.setColor(QColor(54,30,7));
        brush.setColor(QColor(243,239,110));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть
        painter.drawRect(470,630,50,100);
        painter.drawRect(520,630,50,100);
        painter.drawLine(570,680,470,680);
        //дом дверь
        pen.setColor(QColor(54,30,7));
        brush.setColor(QColor(48,24,7));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть
        static const QPointF points4[4]=
        {
            QPointF(665, 765),//левый нижний
            QPointF(665,605),//левый верхний
            QPointF(685, 575),//правый верхний
            QPointF(685, 740) //правый нижний
        };
        painter.drawPolygon(points4, 4);
        pen.setColor(QColor(214,147,1));
        brush.setColor(QColor(48,24,7));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть
        painter.drawPoint(680, 680);

        // озеро
        pen.setWidth(3);
        pen.setColor(QColor(48,24,7));
        //    brush.setColor(QColor(0,0,77));

        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(gradient);//Даём художнику кисть
        painter.drawEllipse(70, 720, 200, 80);
        brush.setColor(QColor(255, 255, 255));
        pen.setColor(QColor(224,221,210));
        painter.setPen(pen);//Даём карандаш художнику
        painter.setBrush(brush);//Даём художнику кисть
        painter.drawEllipse(110, 735, 65, 35);
        pen.setColor(QColor(224,221,210));
        painter.setPen(pen);
        pen.setWidth(1);
        painter.drawEllipse(125, 750, 12, 8);
        painter.drawEllipse(140, 755, 15, 10);
        painter.drawEllipse(150, 745, 8, 4);
        pen.setWidth(5);
    }
    if (zvezd)
    {

        QPainter painter(this);
        QPen pen;
        pen.setWidth(3);
        pen.setColor(QColor(255,255,255));
        painter.setPen(pen);//Даём карандаш художнику
        bool flag;
        int kol = ui->lineEdit->text().toInt(&flag);



        if (flag and kol >0)
        {


            for(int i =0;i<kol;i++)//функция рисования звёзд
            {

                int x;
                int y;
                y = rand() %664-0;
                x = rand() %1001-0;
                if (((1.3*x + y < 1065) or (-1.2*x + 1.094*y< -305) or (x > 705) or (x < 395)) && ((pow(x-129,2) + pow(y - 130,2)) > 4200))
                    painter.drawPoint(x,y);
                else
                    i--;

                //                if(((((x>90)and(x<250)) and ((y>140) and (y<180))) or (((x>105)and(x<210)) and ((y>130) and (y<190)))) && ((pow(x-140,2) + pow(1.1*y - 155,2)) > 1400) )
                //                {
                //                    painter.drawPoint(x,y+600);
                //                }
                //                if(((pow(x-170,2) + pow(2.6*y - 410,2)) < 7500) && ((pow(x-145,2) + pow(1.8*y - 275,2)) > 1600) )
                if(((pow(x-170,2) + pow(2.6*y - 410,2)) < 7500) && ((pow(x-145,2) + pow(1.8*y - 275,2)) > 1600) )
                {
                    painter.drawPoint(x,y+600);
                }

            }

        }

       zvezd = false;
    }








}

void MainWindow::on_pushButton_risyem_clicked()//рисуем домик и что-то вокруг
{
    cl = true;
    repaint();
    ui->lineEdit->show();//показываем то что нужно
    ui->pushButton_zvezd->show();
    ui->pushButton_risyem->hide();
}



void MainWindow::on_pushButton_zvezd_clicked()//рисуем звёзды
{
    zvezd = true;
    repaint();
    bool flag;
    int kol = ui->lineEdit->text().toInt(&flag);
    if(!flag)//если введено не число
    {
        QMessageBox::information(this,"Ошибка","Введено не число",QMessageBox::Ok);

    }
    if(kol <0)//если введено отриц число
    {
        QMessageBox::information(this,"Ошибка","Введено отриц кол-во звёзд",QMessageBox::Ok);
    }

}




