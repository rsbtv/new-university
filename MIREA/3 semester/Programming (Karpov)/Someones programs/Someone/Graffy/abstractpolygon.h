#ifndef ABSTRACTPOLYGON_H
#define ABSTRACTPOLYGON_H

#include "figure.h"

class abstractpolygon : public figure
{
public:
    abstractpolygon();

    int *getPointsX() const;
    void setPointsX(int *newPointsX);

    int *getPointsY() const;
    void setPointsY(int *newPointsY);

    int getPointsCount() const;
    void setPointsCount(int newPointsCount);

protected:
    int *pointsX=nullptr;
    int *pointsY=nullptr;

    int pointsCount=0;
};

#endif // ABSTRACTPOLYGON_H
