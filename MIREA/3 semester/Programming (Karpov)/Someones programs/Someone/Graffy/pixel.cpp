#include "pixel.h"

pixel::pixel() //конструкктор
{

}

void pixel::draw() //рисование пикселя
{
    //painter->drawRect(x, y, 5, 5);
    painter->drawPoint(x, y);
}
