#include "tochka.h"

tochka::tochka()//консттруктор
{
    x=0;
}
//сеттеры (нужна проверка ; - )
void tochka::SetX(int new_x)//сеттер
{
    x=new_x;//задаём новое значение х
}


//геттеры
int tochka::GetX()//геттер
{
    return(x);// возвращаем х
}

