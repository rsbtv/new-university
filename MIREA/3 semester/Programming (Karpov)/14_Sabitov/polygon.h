#ifndef POLYGON_H
#define POLYGON_H

#include"tochka.h"
#include"m_pen.h"
#include"m_brush.h"
#include <QImage>
#include <QPainter>
#include <QMessageBox>


class polygon
{
public:
    polygon();

    void draw(QImage &im, int k);
    void SetPoints(int new_array);

    tochka *points;

    m_pen mpen;
    m_brush mbrush;
};

#endif // POLYGON_H
