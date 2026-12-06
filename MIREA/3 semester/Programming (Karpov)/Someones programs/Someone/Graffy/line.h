#ifndef LINE_H
#define LINE_H

#include "abstractrect.h"

class line : public abstractrect
{
public:
    line();

    //Figure interface
public:
    void draw() override;
};

#endif // LINE_H
