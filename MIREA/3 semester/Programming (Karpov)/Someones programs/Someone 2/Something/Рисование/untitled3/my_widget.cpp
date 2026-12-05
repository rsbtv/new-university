#include "my_widget.h"

my_widget::my_widget(QWidget *parent) : QWidget(parent)
{

}

void my_widget::paintEvent(QPaintEvent *event)
{
    if (img.width()>0 && img.height()>0)
    {
        QPainter painter(this);
        painter.drawImage(0,0,img);
    }
    event->accept();
}

QImage my_widget::getImg() const
{
    return img;
}

void my_widget::setImg(const QImage &value)
{
    img = value;
}

void my_widget::createIm()
{
    img=QImage(this->size(), QImage::Format_ARGB32_Premultiplied);
}
