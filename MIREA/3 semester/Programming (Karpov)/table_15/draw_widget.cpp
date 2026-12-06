#include "draw_widget.h"

draw_widget::draw_widget(QWidget *parent) : QWidget(parent)
{
    im_created=false;
}


void draw_widget::paintEvent(QPaintEvent *)
{   if (im_created)
    {
    QPainter painter (this);
    painter.drawImage(0,0,im);
    }
}
void draw_widget::create_im(int size_x, int size_y)
{if (!im_created)
    {
    im=QImage(size_x,size_y,QImage::Format_ARGB32_Premultiplied);
    im_created=true;
    }
}
