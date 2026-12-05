#ifndef CIRCLE_H
#define CIRCLE_H
#include"tochka.h"
#include"pen.h"
#include"brush_style.h"
#include <QImage>
#include <QPainter>
#include <QMessageBox>

class circle
{
public:
    circle();
    void draw(QImage &im);

    bool SetRad(int new_radius);
    int GetRad();
    tochka start;

    pen ws_pen;
    brush_style ws_brush;
protected:
    int radius;
};

#endif // CIRCLE_H
