#include "color.h"

color::color()
{
    red = 0;
    green = 0;
    blue = 0;
    alpha = 255;//прозрачность
}
void color::SetRGBA(int r, int g, int b, int a)
{
    red = r;
    green = g;
    blue = b;
    alpha = a;//прозрачность

}
void color::GetRGBA(int &r, int &g, int &b, int &a)
{
    r = red;
    g = green;
    b = blue;
    a = alpha;//прозрачность
}
