#include "pixel.h"

pixel::pixel()//конструктор
{

}

void pixel::draw(QImage &im)//рисование точки
{
    QPainter painter(&im);

    QPen pen;
    pen.setWidth(widht);

    QColor color;
    color.setRgb(red,green,blue,alpha);
    pen.setColor(color);
    painter.setPen(pen);

    painter.drawPoint(x, y);
}
