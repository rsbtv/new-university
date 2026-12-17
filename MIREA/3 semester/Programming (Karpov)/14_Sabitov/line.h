#ifndef LINE_H
#define LINE_H

#include "tochka.h"
#include "m_pen.h"
#include "QImage"
#include "QPainter"

class line: public m_pen
{
public:
    line();
    void draw(QImage &im);
//protected:
    tochka start;
    tochka end;

    m_pen mpen;

};

#endif // LINE_H
