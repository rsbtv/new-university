#include "my_widget.h"

My_Widget::My_Widget(QWidget *parent) : QWidget(parent)
{
    im = QImage(1000, 700, QImage::Format_ARGB32_Premultiplied); // высота и ширина окна
}

void My_Widget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);


    painter.drawImage(0, 0, im);

}
