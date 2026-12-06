#include "polygon.h"

polygon::polygon() //конструктор
{

}

void polygon::draw() //рисование полигона
{
    if (pointsCount<=0)
    {
        return;
    }

    QPolygon polygon;

    for (int i=0;i<pointsCount;i++)
    {
        int x=pointsX[i];
        int y=pointsY[i];

        QPoint point(x, y);
        polygon.append(point);
    }

    painter->drawPolygon(polygon);
}
