#include "brokenline.h"

brokenline::brokenline() //конструктор
{

}

void brokenline::draw() //рисование ломаной
{
    if (pointsCount<=0)
    {
        return;
    }

    for (int i=1;i<pointsCount;i++)
    {
        int x1=pointsX[i-1];
        int y1=pointsY[i-1];

        int x2=pointsX[i];
        int y2=pointsY[i];

        painter->drawLine(x1, y1, x2, y2);
    }
}
