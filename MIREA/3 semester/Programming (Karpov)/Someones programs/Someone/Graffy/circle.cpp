#include "circle.h"

circle::circle() //конструктор
{

}

void circle::draw() //рисование окружности
{
    painter->drawEllipse(x, y, 2*radius, 2*radius);
}

void circle::setRadius(int newRadius) //сеттер радиуса окружности
{
    radius = newRadius;
}
