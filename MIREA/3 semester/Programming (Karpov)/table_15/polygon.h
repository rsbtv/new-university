#ifndef POLYGON_H
#define POLYGON_H
#include"tochka.h"
#include"pen.h"
#include"brush_style.h"
#include <QImage>
#include <QPainter>

class polygon
{
public:
    polygon();
    void draw(QImage &im, int k);
    void SetArray(int new_array);

    tochka *array1;

    pen ws_pen;
    brush_style ws_brush;
};

#endif // POLYGON_H
