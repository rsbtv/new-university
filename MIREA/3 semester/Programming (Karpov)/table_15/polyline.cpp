#include "polyline.h"

polyline::polyline()
{

}

void polyline::draw(QImage &im, int k)
{QPainter painter(&im);


    QPen pen;

    QColor color;
    int r,g,b,a;
    ws_pen.GetCol(r,g,b,a);
    color.setRgb(r,g,b,a);
    pen.setColor(color);
    pen.setWidth(ws_pen.GetWidth());//толщина
    pen.setStyle(Qt::PenStyle(ws_pen.GetStyle()));//стиль линии

    painter.setPen(pen);

    QPoint *arr;
    arr = new QPoint[k];

    for (int i = 0; i < k; i++)

    {
        arr[i].setX(array[i].GetX());
        arr[i].setY(array[i].GetY());
    }

    painter.drawPolyline(arr, k);

}

void polyline::SetArray(int new_array)
{
    array = new tochka[new_array];
}
