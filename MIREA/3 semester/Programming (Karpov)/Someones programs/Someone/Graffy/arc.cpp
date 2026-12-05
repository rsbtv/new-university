#include "arc.h"

arc::arc()
{

}

void arc::draw()
{
    painter->drawArc(x, y, w, h, angleStart*16, angleEnd*16);
}

int arc::getAngleStart() const
{
    return angleStart;
}

void arc::setAngleStart(int newAngleStart)
{
    angleStart = newAngleStart % 360;
}

int arc::getAngleEnd() const
{
    return angleEnd;
}

void arc::setAngleEnd(int newAngleEnd)
{
    angleEnd = newAngleEnd % 360;
}
