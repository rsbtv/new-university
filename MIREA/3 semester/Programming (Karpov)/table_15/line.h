#ifndef LINE_H
#define LINE_H
#include "color.h"
#include "tochka.h"
#include <QImage>
#include <QPainter>
#include "pen.h"

class line: public color, public tochka
{
public:
    line();
    void draw(QImage &im);
    tochka point1;
    tochka point2;
    pen wns;
};

#endif // LINE_H
