#ifndef ARCH_H
#define ARCH_H

#include "abstractrect.h"

class arch : public abstractrect
{
public:
    arch();

    //Figure interface
public:
    void draw() override;


    int getAngleStart() const;
    void setAngleStart(int newAngleStart);

    int getAngleEnd() const;
    void setAngleEnd(int newAngleEnd);

private:
    int angleStart=0;
    int angleEnd=0;
};

#endif // ARCH_H
