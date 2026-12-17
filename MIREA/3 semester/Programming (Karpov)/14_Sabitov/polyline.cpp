#include "polyline.h"

polyline::polyline()
{

}

void polyline::SetPoints(int new_points) // устанавливаем массив
{

    points = new tochka[new_points];
}


void polyline::draw(QImage &im, int k) // рисуем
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

    QPoint *arr;
    arr = new QPoint[k];

    for (int i = 0; i < k; i++)

    {
        arr[i].setX(points[i].GetX());
        arr[i].setY(points[i].GetY());
    }

    painter.drawPolyline(arr, k);
}
