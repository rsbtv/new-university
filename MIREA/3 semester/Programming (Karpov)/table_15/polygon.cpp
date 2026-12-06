#include "polygon.h"

polygon::polygon()
{

}
void polygon::SetArray(int new_array) // устанавливаем массив
{

    array1 = new tochka[new_array];
}

void polygon::draw(QImage &im, int k) // рисуем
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

    QPoint *arr;
    arr = new QPoint[k];

    for (int i = 0; i < k; i++)

    {
        arr[i].setX(array1[i].GetX());
        arr[i].setY(array1[i].GetY());
    }

    painter.drawPolygon(arr, k);
}
