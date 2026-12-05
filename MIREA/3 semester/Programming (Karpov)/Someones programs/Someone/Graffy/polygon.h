#ifndef POLYGON_H
#define POLYGON_H

#include <abstractpolygon.h>

class polygon : public abstractpolygon
{
public:
    polygon();

    //Figure interface
public:
    void draw() override;
};

#endif // POLYGON_H
