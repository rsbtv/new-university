#include "ellipse.h"

ellipse::ellipse()
{
    rad_1 = 0;
    rad_2 = 0;
}


bool ellipse::SetRad1(int new_rad1)
{

    if (new_rad1>0)
    {
        rad_1 = new_rad1;
        return true;
    }
    else
        return false;
}

bool ellipse::SetRad2(int new_rad2)
{
    if (new_rad2>0)
    {
        rad_2 = new_rad2;
        return true;
    }
    else
        return false;
}

bool ellipse::SetR(int new_rad1, int new_rad2)
{

    if ((new_rad1 > 0) && (new_rad2 >0))
    {
        rad_1 = new_rad1;
        rad_2 = new_rad2;
        return true;

    }
    else
    {
        return false;
    }
}
void ellipse::GetR(int &cur_rad1, int &cur_rad2)
{
    cur_rad1 = rad_1;
    cur_rad2 = rad_2;
}

int ellipse::GetRad1()
{
    return(rad_1);
}

int ellipse::GetRad2()
{
    return(rad_2);
}

void ellipse::draw(QImage &im)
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

    pen.setStyle(Qt::PenStyle(mpen.GetStyle()));//стиль линиии

    painter.setPen(pen);

    QBrush brush;
    mbrush.GetRGBA(r,g,b,a);
    color.setRgb(r,g,b,a);
    brush.setColor(color);

    brush.setStyle(Qt::BrushStyle(mbrush.GetStyle()));//стиль заливки
    painter.setBrush(brush);

    int x,y,rad1,rad2;
    rad1 = GetRad1();
    rad2 = GetRad2();
    x=start.GetX();
    y=start.GetY();


    painter.drawEllipse(x-rad1,y-rad2,rad1*2,rad2*2);
}
