#include "ellipse.h"

ellipse::ellipse()//конструктор
{
  rad1=0;
  rad2=0;
}

bool ellipse::SetRad1(int new_rad1)
{

    if (new_rad1>0)
    {
        rad1 = new_rad1;
        return true;
    }
    else
        return false;
}

bool ellipse::SetRad2(int new_rad2)
{
    if (new_rad2>0)
    {
        rad2 = new_rad2;
        return true;
    }
    else
        return false;
}

bool ellipse::SetRad(int new_rad1, int new_rad2)
{

    if ((new_rad1 > 0) && (new_rad2 >0))
    {
        rad1 = new_rad1;
        rad2 = new_rad2;
        return true;

    }
    else
    {
        return false;
    }
}
void ellipse::GetRad(int &x, int &y)
{
    x=rad1;
    y=rad2;
}

int ellipse::GetRad1()
{
    return(rad1);
}

int ellipse::GetRad2()
{
    return(rad2);
}

void ellipse::draw(QImage &im)
{
    QPainter painter(&im);
    painter.setRenderHint(QPainter::Antialiasing);
    QPen pen;

    QColor color;
    int r,g,b,a;
    ws_pen.GetCol(r,g,b,a);
    color.setRgb(r,g,b,a);
    pen.setColor(color);

    pen.setWidth(ws_pen.GetWidth());//толщина

    pen.setStyle(Qt::PenStyle(ws_pen.GetStyle()));//стиль линиии

    painter.setPen(pen);

    QBrush brush;
    ws_brush.GetCol(r,g,b,a);
    color.setRgb(r,g,b,a);
    brush.setColor(color);

    brush.setStyle(Qt::BrushStyle(ws_brush.GetStyle()));//стиль заливки
    painter.setBrush(brush);

    int x,y,rad1,rad2;
    rad1=GetRad1();
    rad2=GetRad2();
    x=start.GetX();
    y=start.GetY();


    painter.drawEllipse(x-rad1,y-rad2,rad1*2,rad2*2);
}
