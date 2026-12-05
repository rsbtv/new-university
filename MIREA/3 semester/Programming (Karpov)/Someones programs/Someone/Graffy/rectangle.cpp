#include "rectangle.h"

rectangle::rectangle() //конструктор
{

}

void rectangle::draw() //рисование ломаной
{
    painter->drawRect(x, y, w, h);
}
