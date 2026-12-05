#ifndef ARC_H
#define ARC_H

#include "abstractrect.h"

class arc : public abstractrect
{
public:
    arc();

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

#endif // ARC_H
