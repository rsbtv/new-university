#ifndef BROKENLINE_H
#define BROKENLINE_H

#include <abstractpolygon.h>

class brokenline : public abstractpolygon
{
public:
    brokenline();

    //Figure interface
public:
    void draw() override;
};

#endif // BROKENLINE_H
