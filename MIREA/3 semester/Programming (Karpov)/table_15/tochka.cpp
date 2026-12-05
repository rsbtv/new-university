#include "tochka.h"

tochka::tochka()
{
    x=0;
    y=0;

}

bool tochka:: SetX(int new_x)
{
    if (new_x >= 0)
    {
        x = new_x;
        return true;
    }
    else
    {
        return false;
    }
}
bool tochka::SetY(int new_y)
{
    if (new_y >= 0)
    {
        y = new_y;
        return true;
    }
    else
    {
        return false;
    }
}
bool tochka::SetXY(int new_x, int new_y)
{
    if ((new_x >= 0) and (new_y >= 0))
    {
        x = new_x;
        y = new_y;
        return true;

    }
    else
    {
        return false;
    }
}
int tochka::GetX()
{
    return x;
}
int tochka::GetY()
{
    return y;
}
void tochka::GetXY(int &zn_x, int &zn_y)
{
    zn_x=x;
    zn_y=y;
}
