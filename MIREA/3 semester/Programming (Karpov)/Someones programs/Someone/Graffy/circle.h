#ifndef CIRCLE_H
#define CIRCLE_H

#include <abstractrect.h>

class circle : public abstractrect
{
public:
    circle();

    //Figure interface
public:
    void draw() override;

    void setRadius(int newRadius);
private:
    int radius=0;
};

#endif // CIRCLE_H
