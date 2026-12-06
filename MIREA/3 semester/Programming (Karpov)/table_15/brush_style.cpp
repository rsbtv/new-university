#include "brush_style.h"

brush_style::brush_style()
{
    my_st=3;
}

bool brush_style::SetStyle(int s)
{if ((s>=0)&&(s<=15))
    {
        my_st=s;
        return true;
    }
    else
        return false;

}

int brush_style::GetStyle()
{
    return my_st;
}
