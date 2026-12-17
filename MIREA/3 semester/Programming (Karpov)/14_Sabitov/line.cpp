#include "line.h"

line::line()
{

}
void line::draw(QImage &im)
{
    QPainter painter(&im);
    painter.setRenderHint(QPainter::Antialiasing); //сглаживание

    QPen pen;

    QColor color;
    int r,g,b,a;
    mpen.GetRGBA(r,g,b,a);
    color.setRgb(r,g,b,a);
    pen.setColor(color);


    pen.setWidth(mpen.GetWidth());//толщина
    pen.setStyle(Qt::PenStyle(mpen.GetStyle()));//стиль линии

    painter.setPen(pen);

    painter.drawLine(start.GetX(),start.GetY(),end.GetX(),end.GetY()); //рисование линии
}
