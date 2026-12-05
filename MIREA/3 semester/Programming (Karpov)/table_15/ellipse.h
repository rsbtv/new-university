#ifndef ELLIPSE_H
#define ELLIPSE_H
#include"tochka.h"
#include"pen.h"
#include"brush_style.h"
#include <QImage>
#include <QPainter>

class ellipse
{
public:
    ellipse();
    void draw(QImage &im);

    bool SetRad1(int new_rad);
    int GetRad1(void);

    bool SetRad2(int new_rad);
    int GetRad2(void);

    bool SetRad(int new_rad1,int new_rad2);
    void GetRad(int &x, int &y);

    tochka start;

    pen ws_pen;
    brush_style ws_brush;
protected:
    int rad1;
    int rad2;
};

#endif // ELLIPSE_H
