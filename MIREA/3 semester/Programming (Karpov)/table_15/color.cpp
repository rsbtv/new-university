#include "color.h"

color::color()
{
    red=0;
    green=0;
    blue=0;
    alpha=255;
}

bool color::SetCol(int r, int g, int b, int a)
{   if ((r<0)||(r>255)||(g<0)||(g>255)|| (b<0)||(b>255)|| (a<0)||(a>255))
    {return false;

    }
    else
    {
     red=r;
     green=g;
     blue=b;
     alpha=a;
     return true;
    }

}
void color:: GetCol(int &r, int &g, int &b, int &a)
{
    r=red;
    g=green;
    b=blue;
    a=alpha;
}

