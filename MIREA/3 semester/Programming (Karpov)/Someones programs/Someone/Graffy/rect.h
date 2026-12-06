#ifndef RECT_H
#define RECT_H

#include "abstractrect.h"

class rect : public abstractrect
{
public:
    rect();

    //Figure interface
public:
    void draw() override;
};

#endif // RECT_H
