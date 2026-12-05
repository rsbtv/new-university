#include "rect.h"

rect::rect()
{

}
void rect::draw(QImage &im)//рисуем прямоугольник
{
    QPainter painter(&im);
    QPen pen;



    QColor color;
    int r,g,b,a;
    ws_pen.GetCol(r,g,b,a);
    color.setRgb(r,g,b,a);
    pen.setColor(color);

    pen.setWidth(ws_pen.GetWidth());//толщина

    pen.setStyle(Qt::PenStyle(ws_pen.GetStyle()));//стиль линии

    painter.setPen(pen);

    QBrush brush;
    ws_brush.GetCol(r,g,b,a);
    color.setRgb(r,g,b,a);
    brush.setColor(color);

    brush.setStyle(Qt::BrushStyle(ws_brush.GetStyle()));//стиль заливки
    painter.setBrush(brush);

    int x,y,width,height;
    x=tl_point.GetX();
    y=tl_point.GetY();
    width=br_point.GetX() - x;
    height=br_point.GetY() - y;

    painter.drawRect(x,y,width,height);
}
