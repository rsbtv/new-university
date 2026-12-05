#ifndef ARC_H
#define ARC_H

#include <m_pen.h>
#include <tochka.h>
#include <ellipse.h>
#include <QPainter>
#include <QImage>
#include <QMessageBox>


class arc : public m_pen
{
public:
    arc();
    void draw(QImage &im);

    bool SetStartA(int new_startA);
    int GetStartA(void);

    bool SetSpanA(int new_spanA);
    int GetSpanA(void);

    bool SetAngles(int new_startA,int new_spanA);
    void GetAngles(int &cur_x, int &cur_y);

    tochka start;
    ellipse rad_ellipse;

    m_pen mpen;

protected:
    int startA;
    int spanA;
};

#endif // ARC_H
