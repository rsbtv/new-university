#include "my_widgy.h"

my_widgy::my_widgy(QWidget *parent) : QWidget(parent)
{

}

void my_widgy::paintEvent(QPaintEvent *event) //событие перерисовки
{
    QPainter paint(this);
    paint.drawImage(0, 0, img);

    event->accept();
}

void my_widgy::drawHouse() //рисуем домик со всеми элементами
{
    img=QImage(this->size(), QImage::Format_ARGB32_Premultiplied);

    QPainter painter(&img);

    int starRadius=7; //радиус звезды

    QPen pen;
    int penWidth=2;
    pen.setWidth(penWidth);
    pen.setColor(Qt::green);

    painter.setPen(pen);

    QBrush brush;
    brush.setColor(Qt::green);
    brush.setStyle(Qt::SolidPattern);
    painter.setBrush(brush);

    int w=width(); //ширина
    int h=height(); //высота

    if(w > h)
    {
        w = h;
    }
    else
    {
        h = w;
    }

    QRect geom = this->geometry();
    geom.setWidth(w);
    this->setGeometry(geom);

    w -= penWidth *2 ;
    h -= penWidth *2 ;

    //газон
    double gazon_x=0;
    double gazon_y=h*0.8;
    double gazon_w=w;
    double gazon_h=h*0.2;

    //тело домика
    double house_x=w*0.15;
    double house_y=h*0.3;
    double house_w=w*0.4;
    double house_h=h*0.5;

    //полигон дома
    QPolygon house_pol;
    house_pol.append(QPoint(house_x,house_y));
    house_pol.append(QPoint((house_x+house_w),house_y));
    house_pol.append(QPoint((house_x+house_w),(house_y+house_h)));
    house_pol.append(QPoint(house_x,(house_y+house_h)));

    //крыша домика
    double tri_x[3];
    double tri_y[3];

    tri_x[0]=house_x;
    tri_y[0]=house_y;

    tri_x[2]=house_x+house_w;
    tri_y[2]=house_y;

    tri_x[1]=(tri_x[0]+tri_x[2])/2.0;
    tri_y[1]=house_y-h*0.15;

    QPolygon triangle;
    triangle.append(QPoint(tri_x[0], tri_y[0]));
    triangle.append(QPoint(tri_x[1], tri_y[1]));
    triangle.append(QPoint(tri_x[2], tri_y[2]));

    //дверь
    double door_x=house_x+house_w*0.65;
    double door_y=house_y+house_h*0.6;
    double door_w=house_w*0.28;
    double door_h=house_h*0.4;

    //дверная ручка
    double door_handle_x=door_x+door_w*0.15;
    double door_handle_y=door_y+door_h*0.5;
    double door_handle_radius_w=door_w*0.1;
    double door_handle_radius_h=door_w*0.1;

    //тропинка к дому
    double rec_x[4];
    double rec_y[4];

    rec_x[0]=door_x;
    rec_y[0]=door_y+door_h;

    rec_x[1]=door_x+door_w;
    rec_y[1]=door_y+door_h;

    rec_x[2]=(door_x+door_w)-door_w*0.6;
    rec_y[2]=(door_y+door_h)+gazon_h;

    rec_x[3]=door_x-door_w;
    rec_y[3]=(door_y+door_h)+gazon_h;

    //луна
    double moon_x=w*0.85;
    double moon_y=h*0.15;
    double moon_radius_w=w*0.1;
    double moon_radius_h=h*0.1;

    const qreal Pi=3.1415926;
    qreal R=h*0.05;;
    const int x=moon_x+moon_radius_w/2;
    const int y=moon_y+moon_radius_h/2;

    QPolygon moon;
    for (int i=0 ;i<120 ;i++)
    {
        int x1=x+R*cos(135+(2*Pi*i/120));
        int y1=y+R*sin(135+(2*Pi*i/120));

        moon.append(QPoint(x1,y1));
    }

    //окно 1(первый этаж)
    double w1_x=house_x+house_w*0.15;
    double w1_y=house_y+house_h*0.6;
    double w1_w=house_w*0.3;
    double w1_h=house_h*0.25;

    //окно 2(второй этаж слева)
    double w2_x=house_x+house_w*0.15;
    double w2_y=house_y+house_h*0.15;
    double w2_w=house_w*0.3;
    double w2_h=house_h*0.25;

    //окно 3(второй этаж справа)
    double w3_x=house_x+house_w*0.55;
    double w3_y=house_y+house_h*0.15;
    double w3_w=house_w*0.3;
    double w3_h=house_h*0.25;

    //озеро
    double lake_x=gazon_w*0.6;
    double lake_y=gazon_y+gazon_h*0.2;
    double lake_radius_w=gazon_w*0.35;
    double lake_radius_h=gazon_h*0.6;

    //отраженная часть луны
    double moon_image_x=(lake_x+3*lake_radius_w/4)-1;
    double moon_image_y=lake_y+lake_radius_h/4;
    double moon_image_radius_w=lake_radius_w/4;
    double moon_image_radius_h=lake_radius_h/2;

    //небо
    pen.setColor(QColor(0,33,55));
    brush.setColor(QColor(0,33,55));
    painter.setPen(pen);
    painter.setBrush(brush);
    painter.drawRect(0,0,w,h);

    //звездочки
    //зона рисования
    int zone_x_start[5];
    int zone_y_start[5];
    int zone_x_end[5];
    int zone_y_end[5];

    //зона 1 (слева от домика)
    zone_x_start[0]=0;
    zone_y_start[0]=0;
    zone_x_end[0]=house_x;
    zone_y_end[0]=gazon_y;

    //qDebug() << "слева от домика - " << zone_x_start[0] <<  zone_y_start[0] << zone_x_end[0] << zone_y_end[0];

    //зона 2 (справа от домика)
    zone_x_start[1]=house_x+house_w;
    zone_y_start[1]=0;
    zone_x_end[1]=w;
    zone_y_end[1]=gazon_y;

    //qDebug() << "справа от домика - " << zone_x_start[1] <<  zone_y_start[1] << zone_x_end[1] << zone_y_end[1];

    //зона 3 (над домиком)
    zone_x_start[2]=house_x;
    zone_y_start[2]=0;
    zone_x_end[2]=house_x+house_w;
    zone_y_end[2]=tri_y[1];

    //qDebug() << "над домиком - " << zone_x_start[2] <<  zone_y_start[2] << zone_x_end[2] << zone_y_end[2];

    //зона 4 (слева от крыши)
    zone_x_start[3]=tri_x[0];
    zone_y_start[3]=tri_y[0];
    zone_x_end[3]=tri_x[1];
    zone_y_end[3]=tri_y[1];

    //qDebug() << "слева от крыши - " << zone_x_start[3] <<  zone_y_start[3] << zone_x_end[3] << zone_y_end[3];

    //зона 5 (справа от крыши)
    zone_x_start[4]=tri_x[2];
    zone_y_start[4]=tri_y[2];
    zone_x_end[4]=tri_x[1];
    zone_y_end[4]=tri_y[1];

    //qDebug() << "справа от крыши - " << zone_x_start[4] <<  zone_y_start[4] << zone_x_end[4] << zone_y_end[4];

    //рисуем звезды
    pen.setColor(Qt::yellow);
    brush.setColor(Qt::yellow);
    painter.setPen(pen);
    painter.setBrush(brush);

    int count=0;//кол-во звезд, которое нарисовали
//    // для отладки
//    int *mas_star_x = nullptr;
//    int *mas_star_y = nullptr;
//    if(starsCount > 0)
//    {
//        mas_star_x = new int [starsCount];
//        mas_star_y = new int [starsCount];
//    }

    while (count<starsCount)
    {
        int max_x=w; //максимальный Х - ширина
        int max_y=gazon_y; //максимальный Y - высота
        int star_x=rand()%max_x-starRadius/*+starRadius/2*/;
        int star_y=rand()%max_y-starRadius/*+starRadius/2*/;

        QPolygon star;
        star.append(QPoint(star_x,star_y-starRadius));
        star.append(QPoint((star_x+2),(star_y-2)));
        star.append(QPoint((star_x+starRadius),(star_y-2)));
        star.append(QPoint((star_x+starRadius/2),(star_y+1)));
        star.append(QPoint((star_x+starRadius-2),(star_y+starRadius)));
        star.append(QPoint(star_x,(star_y+starRadius/2)));
        star.append(QPoint((star_x-starRadius+2),(star_y+starRadius)));
        star.append(QPoint((star_x-starRadius/2),(star_y+1)));
        star.append(QPoint((star_x-starRadius),(star_y-2)));
        star.append(QPoint((star_x-2),(star_y-2)));

        bool flag_allow_draw=false; //флаг разрешения рисования
        //проверяем на наличие в зонах 1-3
        for (int i=0;i<3;i++)
        {
            if (star_x>=zone_x_start[i] && star_y>=zone_y_start[i] && star_x<=zone_x_end[i] && star_y<=zone_y_end[i])
            {
                if (PolygonCollision(house_pol,star))
                {
                    flag_allow_draw=false;
                }
                else
                {
                    flag_allow_draw=true;
                    if (PolygonCollision(moon,star))
                    {
                        flag_allow_draw=false;
                    }
                }
                //qDebug() << "Разрешено рисование в зоне " << i+1;
                break;
            }
        }

        if (!flag_allow_draw) //если звезда находится в зонах 4-5
        {
            //если координата звезды находится в зоне крыши
            if (star_x>=tri_x[0] && star_x<=tri_x[2] && star_y>=tri_y[1] && star_y<=tri_y[0])
            {
                //пробуем
                if (PolygonCollision(triangle,star))
                {
                    flag_allow_draw=false;
                }
                else
                {
                    flag_allow_draw=true;
                }

//                //если звезда слева от верхней точки крыши, то она в зоне 4
//                if (star_x<=tri_x[1])
//                {
//                    //проверяем зону 4
//                    int k=(int)getK((double)zone_x_start[3], (double)zone_y_start[3], (double)zone_x_end[3], (double)zone_y_end[3]);
//                    int b=(int)getB((double)zone_x_start[3], (double)zone_y_start[3], (double)zone_x_end[3], (double)zone_y_end[3]);
//                    //получили уравнение y=k*x+b

//                    int line_y=k*star_x+b; //считаем значение y на прямой для координаты x звезды
//                    if (star_y<=line_y)// звезда находится над прямой
//                    {
//                        qDebug() << "Разрешено рисование в зоне " << 4 << " k =" << k << " b = " << b;
//                        flag_allow_draw=true;
//                    }
//                }
//                else //иначе то же самое с зоной 5
//                {
//                    //проверяем зону 5
//                    int k=getK(zone_x_start[4], zone_y_start[4], zone_x_end[4], zone_y_end[4]);
//                    int b=getB(zone_x_start[4], zone_y_start[4], zone_x_end[4], zone_y_end[4]);
//                    //получили уравнение y=k*x+b

//                    int line_y=k*star_x+b; //считаем значение y на прямой для координаты x звезды
//                    if (star_y<=line_y)// звезда находится над прямой
//                    {
//                        qDebug() << "Разрешено рисование в зоне " << 5 << " k =" << k << " b = " << b;
//                        flag_allow_draw=true;
//                    }
//                }
            }
        }

//        //проверка на луну
//        if (flag_allow_draw)
//        {
//            int dlina=getLengthBetweenPonts(star_x, star_y, moon_x+moon_radius_w/2, moon_y+moon_radius_h/2); //получаем расстояние между звездой и центром луны
//            if (dlina<moon_radius_w/2 || dlina<moon_radius_h/2) //если расстояние меньше радиуса
//            {
//                qDebug() << "Запрещено рисование в зоне луны";
//                flag_allow_draw=false; //то рисовать нельзя
//            }
//        }

        //если можно рисовать звезду
        if (flag_allow_draw)
        {
//            mas_star_x[count] = star_x;
//            mas_star_y[count] = star_y;

//            painter.drawEllipse(star_x, star_y, starRadius, starRadius); //рисуем звезду
            painter.drawPolygon(star);
            count++; //увеличиваем количество нарисованных звезд

            //qDebug() << "x = " << star_x << " y = " << star_y;
        }
    }

    //газон
    pen.setColor(QColor(0,128,31));
    brush.setColor(QColor(0,128,31));
    painter.setPen(pen);
    painter.setBrush(brush);

    painter.drawRect(gazon_x,gazon_y,gazon_w,gazon_h);

    //домик
    pen.setColor(Qt::black);
    brush.setColor(QColor(245, 245, 200));

    painter.setPen(pen);
    painter.setBrush(brush);

    painter.drawRect(house_x,house_y,house_w,house_h);

    //крыша
    brush.setColor(QColor(128, 25, 0));
    painter.setBrush(brush);

    painter.drawPolygon(triangle);

    //дверь
    brush.setColor(QColor(111,78,55));
    pen.setWidth(2);
    pen.setColor(Qt::black);

    painter.setPen(pen);
    painter.setBrush(brush);

    painter.drawRect(door_x,door_y,door_w,door_h);

    //дверная ручка
    pen.setWidth(1);
    brush.setColor(Qt::white);
    painter.setBrush(brush);
    painter.setPen(pen);

    painter.drawEllipse(door_handle_x,door_handle_y,door_handle_radius_w,door_handle_radius_h);

    //тропинка к дому
    QPolygon footway;
    footway.append(QPoint(rec_x[0], rec_y[0]));
    footway.append(QPoint(rec_x[1], rec_y[1]));
    footway.append(QPoint(rec_x[2], rec_y[2]));
    footway.append(QPoint(rec_x[3], rec_y[3]));

    pen.setWidth(2);
    painter.setPen(pen);
    brush.setColor(QColor(41,49,51));

    painter.setBrush(brush);

    painter.drawPolygon(footway);

    //окно 1(первый этаж)
    pen.setWidth(4);
    painter.setPen(pen);
    brush.setColor(Qt::white);
    painter.setBrush(brush);

    painter.drawRect(w1_x,w1_y,w1_w,w1_h);

    brush.setColor(QColor(242,242,73));
    painter.setBrush(brush);

    painter.drawRect(w1_x,w1_y,w1_w/2,w1_h/2);
    painter.drawRect(w1_x+w1_w/2,w1_y,w1_w/2,w1_h/2);
    painter.drawRect(w1_x,w1_y+w1_h/2,w1_w/2,w1_h/2);
    painter.drawRect(w1_x+w1_w/2,w1_y+w1_h/2,w1_w/2,w1_h/2);

    //окно 2(второй этаж слева)
    brush.setColor(Qt::white);
    painter.setBrush(brush);

    painter.drawRect(w2_x,w2_y,w2_w,w2_h);

    brush.setColor(QColor(242,242,73));
    painter.setBrush(brush);

    painter.drawRect(w2_x,w2_y,w2_w/2,w2_h/2);
    painter.drawRect(w2_x+w2_w/2,w2_y,w2_w/2,w2_h/2);
    painter.drawRect(w2_x,w2_y+w2_h/2,w2_w/2,w2_h/2);
    painter.drawRect(w2_x+w2_w/2,w2_y+w2_h/2,w2_w/2,w2_h/2);

    //окно 3(второй этаж справа)
    brush.setColor(Qt::white);
    painter.setBrush(brush);

    painter.drawRect(w3_x,w3_y,w3_w,w3_h);

    brush.setColor(QColor(242,242,73));
    painter.setBrush(brush);

    painter.drawRect(w3_x,w3_y,w3_w/2,w3_h/2);
    painter.drawRect(w3_x+w3_w/2,w3_y,w3_w/2,w3_h/2);
    painter.drawRect(w3_x,w3_y+w3_h/2,w3_w/2,w3_h/2);
    painter.drawRect(w3_x+w3_w/2,w3_y+w3_h/2,w3_w/2,w3_h/2);

    //озеро
    pen.setWidth(3);
    pen.setColor(Qt::blue);
    brush.setColor(QColor(30,180,255));

    painter.setPen(pen);
    painter.setBrush(brush);

    painter.drawEllipse(lake_x,lake_y,lake_radius_w,lake_radius_h);

    //луна
    pen.setColor(QColor(80,80,80));
    pen.setWidth(2);
    brush.setColor(Qt::white);

    painter.setPen(pen);
    painter.setBrush(brush);

//    painter.drawEllipse(moon_x,moon_y,moon_radius_w,moon_radius_h);
    painter.drawPolygon(moon);

    //отраженная часть луны
    pen.setWidth(2);
    pen.setColor(QColor(80,80,80,60));

    painter.setPen(pen);

    painter.drawEllipse(moon_image_x,moon_image_y,moon_image_radius_w,moon_image_radius_h);

//    //отражаем звезды
//    //провекра на отражение
//    int count_image=0;

//    while (count_image<starsCount)
//    {
//        bool flag_allow_draw_image=false;

//        int max_image_x=w; //максимальный Х - ширина
//        int max_image_y=gazon_y; //максимальный Y - высота
//        int star_image_x=rand()%max_image_x+starRadius/2;
//        int star_image_y=rand()%max_image_y+starRadius/2;
//        if (star_image_x>0.6*w && star_image_x<0.95*w && star_image_y>0.04*h && star_image_y<0.16*h)
//        {
//            star_image_y=star_image_y+h*0.8;
//            int dlina_out=getLengthBetweenPonts(star_image_x,star_image_y,moon_image_x+moon_image_radius_w/2,moon_image_y+moon_image_radius_h/2);
//            if (dlina_out<moon_image_radius_w/2 || dlina_out<moon_image_radius_h/2)
//            {
//                flag_allow_draw_image=false;
//            }
//            else
//            {
//                int dlina_in=getLengthBetweenPonts(star_image_x,star_image_y,lake_x+lake_radius_w/2,lake_y+lake_radius_h/2);
//                if (dlina_in<lake_radius_w/2 || dlina_in<lake_radius_h/2)
//                {
//                    flag_allow_draw_image=true;
//                }
//                else
//                {
//                    flag_allow_draw_image=false;
//                }
//            }
//        }

//        if (flag_allow_draw_image)
//        {
//            pen.setColor(QColor(255,255,0,60));
//            brush.setColor(QColor(255,255,0,60));
//            painter.setPen(pen);
//            painter.setBrush(brush);

//            painter.drawEllipse(star_image_x,star_image_y,starRadius,starRadius);
//            count_image++;
//        }
//    }

//    // для отладки
//    if(starsCount > 0)
//    {
//        pen.setColor(Qt::red)    ;
//        brush.setColor(Qt::red);
//        painter.setPen(pen);
//        painter.setBrush(brush);

//        for (int i=0; i< starsCount; i++)
//        {
//            painter.drawRect(mas_star_x[i], mas_star_y[i], starRadius, starRadius);
//        }
//    }

}

double my_widgy::getB(double x1, double y1, double x2, double y2) //функция нахождения коэффициента b для уравнения прямой y=k*x+b
{
    return y2-(x2*(y2-y1))/(x2-x1);
}

double my_widgy::getK(double x1, double y1, double x2, double y2) //функция нахождения коэффициента k для уравнения прямой y=k*x+b
{
    return (y2-y1)/(x2-x1);
}

double my_widgy::getLengthBetweenPonts(double x1, double y1, double x2, double y2) //функция нахождения длины между двумя точками
{
    return sqrt(pow((x2-x1),2) + pow((y2-y1),2));
}

bool my_widgy::PolygonCollision(QPolygon firstPolygon, QPolygon secondPolygon, bool inversion) //функция проверки наложения полигонов
{
    if (!inversion)
    {
        for(int i=0;i<secondPolygon.length();i++)
        {
            if (firstPolygon.containsPoint(secondPolygon.at(i),Qt::OddEvenFill))
            {
                return true;
            }
        }
    }
    else
    {
        for(int i=0;i<secondPolygon.length();i++)
        {
            int x=secondPolygon.at(i).x();
            int y=height()/**0.8*/-secondPolygon.at(i).y();
            if (!firstPolygon.containsPoint(QPoint(x, y), Qt::OddEvenFill))
            {
                return false;
            }
        }
        return true;
    }

    return false;
}
