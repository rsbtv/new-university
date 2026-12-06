#include "ellipse.h"

ellipse::ellipse() //конструктор
{

}

void ellipse::draw() //рисование эллипса
{
    painter->drawEllipse(x, y, 2*w, 2*h);
}
