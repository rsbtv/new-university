#include "my_widget.h"

my_widget::my_widget(QWidget *parent) : QWidget(parent) //конструктор
{

}

void my_widget::paintEvent(QPaintEvent *event) //событие перерисовки
{
    QPainter paint(this);
    paint.drawImage(0, 0, img);

    event->accept();
}

void my_widget::setImage(const QImage &newImage) //сеттер изображения
{
    img=newImage;
}
