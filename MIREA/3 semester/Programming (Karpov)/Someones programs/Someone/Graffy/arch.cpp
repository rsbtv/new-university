#include "arch.h"

arch::arch() //конструктор
{

}

void arch::draw() //рисование дуги
{
    painter->drawArc(x, y, 2*w, 2*h ,angleStart * 16, angleEnd * 16);
}

int arch::getAngleStart() const //геттер начального угла
{
    return angleStart;
}

void arch::setAngleStart(int newAngleStart) //сеттер начального угла
{
    if (newAngleStart<0)
    {
        angleStart = (360+newAngleStart) % 360;
    }
    else
    {
        angleStart = newAngleStart % 360;
    }
//    angleStart = newAngleStart % 360;
}

int arch::getAngleEnd() const //геттер конечного угла
{
    return angleEnd;
}

void arch::setAngleEnd(int newAngleEnd) //сеттер конечного угла
{
    int NewAS=getAngleStart();


    if (newAngleEnd<0)
    {
        angleEnd = (360+newAngleEnd-abs(NewAS)) % 360;
    }
    else
    {
        if (angleEnd<NewAS)
        {
            angleEnd=newAngleEnd+360-abs(NewAS);
        }
        else
        {
            angleEnd = (newAngleEnd-abs(NewAS)) % 360;
        }

    }
    //    angleEnd = newAngleEnd % 360;
}
