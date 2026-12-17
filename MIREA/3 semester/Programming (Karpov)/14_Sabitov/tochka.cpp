#include "tochka.h"

tochka::tochka()//конструктор
{
    x = 0;
    y = 0;
}
bool tochka::SetX(int new_x)//сеттеры (нужна проверка )
{
    if (x >= 0)
    {
        x = new_x;
        return true;
    }
    else
        return false;
}

bool tochka::SetY(int new_y)//сеттеры (нужна проверка )
{
    if (y >= 0)
    {
        y = new_y;
        return true;
    }
    else
        return false;
}

bool tochka::SetXY(int new_x,int new_y)//сеттеры (нужна проверка )
{
    if (x >= 0 && y >= 0)
    {
        x = new_x;
        y = new_y;
        return true;
    }
    else
        return false;
}
//геттеры

int tochka::GetX() //получить х
{
    return(x);
}

int tochka::GetY() //получить у
{
    return(y);
}

void tochka::GetXY(int &cur_x,int &cur_y) //получить х и у
{
    cur_x=x;
    cur_y=y;
}
