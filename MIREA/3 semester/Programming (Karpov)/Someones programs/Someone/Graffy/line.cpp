#include "line.h"

line::line() //конструктор
{

}

void line::draw() //рисование прямой
{
    painter->drawLine(x, y, w, h);
}
