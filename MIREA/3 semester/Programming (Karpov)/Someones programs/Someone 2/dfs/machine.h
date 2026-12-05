#ifndef MACHINE_H
#define MACHINE_H

#include <QPainter>
#include <my_widget.h>
#include <QImage>

class machine
{
public:
    machine();

    void setXY(int cur_x, int cur_y);

    void drawMachine(QImage &im);


private:
    int x,y;
};

#endif // MACHINE_H
