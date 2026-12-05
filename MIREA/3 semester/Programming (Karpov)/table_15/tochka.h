#ifndef TOCHKA_H
#define TOCHKA_H

#include "pen.h"
class tochka
{
public:
    tochka();
    bool SetX(int new_x);
    bool SetY(int new_y);
    bool SetXY(int new_x, int new_y);
    int GetX();
    int GetY();
    void GetXY(int &zn_x, int &zn_y);
    pen wns;


    protected:
    int x;
    int y;
};

#endif // TOCHKA_H
