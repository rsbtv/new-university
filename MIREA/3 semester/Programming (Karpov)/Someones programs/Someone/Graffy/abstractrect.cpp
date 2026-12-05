#include "abstractrect.h"

abstractrect::abstractrect() //конструктор
{

}

void abstractrect::setX(int newX) //сеттер координаты "х" верхней вершины прямоугольника
{
    x=newX;
}

void abstractrect::setY(int newY) //сеттер координаты "у" верхней вершины прямоугольника
{
    y=newY;
}

void abstractrect::setW(int newW) //сеттер ширины прямоугольника
{
    w=newW;
}

void abstractrect::setH(int newH) //сеттер высоты прямоугольника
{
    h=newH;
}
