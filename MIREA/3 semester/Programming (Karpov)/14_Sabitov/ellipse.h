#ifndef ELLIPSE_H
#define ELLIPSE_H

#include <tochka.h>
#include <m_pen.h>
#include <m_brush.h>
#include <QPainter>
#include <QImage>
#include <QMessageBox>


class ellipse
{
public:
    ellipse();
    void draw(QImage &im);

    bool SetRad1(int new_rad1);
    int GetRad1(void);

    bool SetRad2(int new_rad2);
    int GetRad2(void);

    bool SetR(int new_rad1, int new_rad2);
    void GetR(int &cur_rad1, int &cur_rad2);

    tochka start;

    m_pen mpen;
    m_brush mbrush;

protected:
    int rad_1;
    int rad_2;
};

#endif // ELLIPSE_H
