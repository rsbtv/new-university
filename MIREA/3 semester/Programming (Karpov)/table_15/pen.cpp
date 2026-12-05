#include "pen.h"

pen::pen()
{
    my_width = 1;
    my_style = 1;
}

bool pen::SetStyle(int s)
{
    if ((s>=0)and(s<=5))
    {
        my_style=s;
        return true;
    }
    else
        return false;
}

int pen::GetStyle()
{
    return my_style;

}
bool pen::SetWidth(int w)//установка ширины
{
    if ((w>=1)and(w<=21))
    {
        my_width=w;
        return true;
    }
    else
        return false;
}

int pen ::GetWidth()//получение ширины
{
    return my_width;
}
