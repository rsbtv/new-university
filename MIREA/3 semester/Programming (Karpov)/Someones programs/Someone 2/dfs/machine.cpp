#include "machine.h"

machine::machine()//конструктор
{
    x = 0;
    y = 0;
}

void machine::setXY(int cur_x, int cur_y)//сеттер
{
    this->x=cur_x;
    this->y=cur_y;
}

void machine::drawMachine(QImage &im)
{
    QPainter painter(&im);//Художник
    QPen pen;//карандаш
    QBrush brush;

    brush.setColor(Qt::green);
    brush.setStyle(Qt::SolidPattern);//присваиваем значение стиля
    pen.setColor(Qt::black);
    pen.setStyle(Qt::NoPen);
    painter.setPen(pen);
    painter.setBrush(brush);
    painter.drawRect(90+x, 50+y, 150, 65);
    painter.drawRect(240+x,80+y, 50, 35);

    brush.setColor(Qt::yellow);
    brush.setStyle(Qt::SolidPattern);//присваиваем значение стиля
    pen.setColor(Qt::yellow);
    pen.setStyle(Qt::NoPen);
    painter.setPen(pen);
    painter.setBrush(brush);
    painter.drawRect(280+x,80+y, 10,10);
    painter.drawRect(90+x, 90+y, 7, 20);

    QColor color;
    color.setRgb(128, 166, 255);
    brush.setColor(color);
    brush.setStyle(Qt::SolidPattern);//присваиваем значение стиля
    pen.setColor(color);
    pen.setStyle(Qt::NoPen);
    painter.setPen(pen);
    painter.setBrush(brush);
    painter.drawRect(165+x,50+y, 75,30);

    //
    brush.setColor(Qt::black);
    brush.setStyle(Qt::SolidPattern);//присваиваем значение стиля
    pen.setColor(Qt::black);
    painter.setPen(pen);
    painter.setBrush(brush);
    //
    painter.drawEllipse(100+x,100+y,30,30);
    painter.drawEllipse(200+x,100+y,30,30);
}
