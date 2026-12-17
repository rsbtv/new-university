#include "circle.h"

circle::circle()
{
    rad = 0;
}

bool circle::SetRad(int new_r)//установка радиуса
{
    if (new_r>0)
    {
        rad = new_r;
        return true;
    }
    else
    {
        return false;
    }

}

int circle::GetRad()//возвращение радиуса
{
    return(rad);
}

void circle::draw(QImage &im)//рисуем круг
{
    QPainter painter(&im);
    painter.setRenderHint(QPainter::Antialiasing);
    QPen pen;

    QColor color;
    int r,g,b,a;
    mpen.GetRGBA(r,g,b,a);
    color.setRgb(r,g,b,a);
    pen.setColor(color);

    pen.setWidth(mpen.GetWidth());//толщина

    pen.setStyle(Qt::PenStyle(mpen.GetStyle()));//стиль линии

    painter.setPen(pen);

    QBrush brush;
    mbrush.GetRGBA(r,g,b,a);
    color.setRgb(r,g,b,a);
    brush.setColor(color);

    brush.setStyle(Qt::BrushStyle(mbrush.GetStyle()));//стиль заливки
    painter.setBrush(brush);

    int x,y,rad;
    rad = GetRad();
    x = start.GetX();
    y = start.GetY();


    painter.drawEllipse(x-rad,y-rad,rad*2,rad*2);
}
