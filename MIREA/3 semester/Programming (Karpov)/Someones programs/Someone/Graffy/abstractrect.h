#ifndef ABSTRACTRECT_H
#define ABSTRACTRECT_H

#include "figure.h"

class abstractrect : public figure
{
public:
    abstractrect();

    void setX(int newX);
    void setY(int newY);
    void setW(int newW);
    void setH(int newH);

protected:
    int x;
    int y;
    int w;
    int h;
};

#endif // ABSTRACTRECT_H
