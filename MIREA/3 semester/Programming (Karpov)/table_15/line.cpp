#include "line.h"

line::line()
{

}
void line::draw(QImage &im)
{    QPainter painter(&im);

     QPen pen;

     QColor color;
     int r,g,b,a;
     wns.GetCol(r,g,b,a);
     color.setRgb(r,g,b,a);
     pen.setColor(color);


     pen.setWidth(wns.GetWidth());//толщина
     pen.setStyle(Qt::PenStyle(wns.GetStyle()));//стиль линии

     painter.setPen(pen);

     painter.drawLine(point1.GetX(),point1.GetY(),point2.GetX(),point2.GetY());

}
