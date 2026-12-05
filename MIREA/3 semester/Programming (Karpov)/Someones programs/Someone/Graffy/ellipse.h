#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "abstractrect.h"

class ellipse : public abstractrect
{
public:
    ellipse();

    //Figure interface
public:
    void draw() override;
};

#endif // ELLIPSE_H
