#include "my_pen.h"

my_pen::my_pen() //конструктор
{
    widht=1;
    my_style=0;

}

void my_pen::SetWidth(int n_w)//устанавливаем ширину
{
    widht=n_w;
}

int my_pen ::GetWidth(void)//возвращаем ширину
{
    return widht;
}

void my_pen::SetStyle(int n_s)//устанавливаем стиль
{
     my_style=n_s;
}

int my_pen ::GetStyle(void)//возвращаем стиль стиль
{
    return my_style;
}
