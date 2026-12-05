#include "abstractpolygon.h"

abstractpolygon::abstractpolygon() //конструктор
{

}

int *abstractpolygon::getPointsX() const //геттер координат "х" точек вершин
{
    return pointsX;
}

void abstractpolygon::setPointsX(int *newPointsX) //сеттер координат "х" точек вершин
{
    pointsX = newPointsX;
}

int *abstractpolygon::getPointsY() const //геттер координат "y" точек вершин
{
    return pointsY;
}

void abstractpolygon::setPointsY(int *newPointsY) //сеттер координат "y" точек вершин
{
    pointsY = newPointsY;
}

int abstractpolygon::getPointsCount() const //геттер количества вершин
{
    return pointsCount;
}

void abstractpolygon::setPointsCount(int newPointsCount) //сеттер количества вершин
{
    pointsCount = newPointsCount;
}
