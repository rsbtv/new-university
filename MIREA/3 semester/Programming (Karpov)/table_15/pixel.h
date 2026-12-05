#ifndef PIXEL_H
#define PIXEL_H
#include "color.h"
#include "tochka.h"
#include "pen.h"
#include <QImage>
#include <QPainter>
class pixel: public color, public tochka
{
public:
    pixel();
    void draw(QImage &im);

};

#endif // PIXEL_H
