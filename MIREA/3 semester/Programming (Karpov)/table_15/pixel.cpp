#include "pixel.h"

pixel::pixel()
{

}

void pixel::draw(QImage &im)
{   QColor color;
    alpha=255;
    color.setRgb(red,green,blue,alpha);
    QPainter painter(&im);
    QPen pen;
    pen.setColor(color);
    pen.setWidth(wns.GetWidth());
    painter.setPen(pen);
    painter.drawPoint(x,y);

}
