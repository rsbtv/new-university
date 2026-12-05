#include "figure.h"

figure::figure() //конструктор
{

}

void figure::setPainter(QPainter *newPainter) //сеттер чертежника
{
    painter=newPainter;
}
