#include "my_widget.h"

my_widget::my_widget(QWidget *parent)//конструктор
    : QWidget{parent}
{//инициализация
    im_created=false;
}

void my_widget::paintEvent(QPaintEvent *)//метод рисования
{
    if(im_created)
    {
        QPainter painter(this);//художник
        painter.drawImage(0,0,im);//рисуй

    }
}

void my_widget::create_im(int size_x, int size_y)//метод создания изображения
{
    if (!im_created)
    {//не создано
        im=QImage(size_x,size_y,QImage::Format_ARGB32_Premultiplied);
        im_created=true;//А вот теперь создано!
    }
}
