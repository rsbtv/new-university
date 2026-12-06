#include "circle.h"

circle::circle()
{
    radius = 0;
}

bool circle::SetRad(int new_radius)//установка радиуса
{
    if (new_radius>0)
    {
        radius = new_radius;
        return true;
    }
    else
    {
        return false;
    }
}
    int circle::GetRad()//возвращение радиуса
    {
        return(radius);
    }

    void circle::draw(QImage &im)//рисуем круг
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

        int x,y,rad;
        rad=GetRad();
        x=start.GetX();
        y=start.GetY();


        painter.drawEllipse(x-rad,y-rad,rad*2,rad*2);
    }

