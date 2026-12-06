#ifndef POLYLINE_H
#define POLYLINE_H
#include"tochka.h"
#include"pen.h"
#include <QImage>
#include <QPainter>

class polyline
{
public:
    polyline();

    void draw(QImage &im, int k);
    void SetArray(int new_array);
    tochka *array;
    pen ws_pen;
};

#endif // POLYLINE_H
