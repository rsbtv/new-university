#ifndef RECT_H
#define RECT_H
#include"tochka.h"
#include"pen.h"
#include "brush_style.h"
#include "color.h"
#include <QImage>
#include <QPainter>

class rect
{
public:
    rect();
    void draw(QImage &im);
    tochka tl_point;//начало
    tochka br_point;//конец
    pen ws_pen;
    brush_style ws_brush;
};

#endif // RECT_H
