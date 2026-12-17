#include "m_pen.h"


m_pen::m_pen() //конструктор
{
    width = 1;
    style = 1;

}

bool m_pen::SetWidth(int n_w)
{
    if ((n_w >= 1 ) && (n_w <= 21))
    {
        width = n_w;
        return true;
    }
    else
        return false;
}

int m_pen::GetWidth()
{
    return width;
}

bool m_pen::SetStyle(int n_s)
{
    if ((n_s>=0)&&(n_s<=5))
    {
        style=n_s;
        return true;
    }
    else
        return false;
}

int m_pen::GetStyle()
{
    return style;
}
