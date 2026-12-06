#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <abstractrect.h>

class rectangle : public abstractrect
{
public:
    rectangle();

    //Figure interface
public:
    void draw() override;
};

#endif // RECTANGLE_H
