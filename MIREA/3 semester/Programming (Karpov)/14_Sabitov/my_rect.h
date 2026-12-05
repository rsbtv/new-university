#ifndef MY_RECT_H
#define MY_RECT_H

#include "tochka.h"
#include "m_pen.h"
#include "m_brush.h"
#include <QImage>
#include <QPainter>

class my_rect //: public m_pen, public m_brush
{
public:
    my_rect();
    void draw(QImage &im);
//protected:
    tochka top_left;
    tochka bottom_right;

    m_pen mpen;
    m_brush mbrush;
};

#endif // MY_RECT_H
