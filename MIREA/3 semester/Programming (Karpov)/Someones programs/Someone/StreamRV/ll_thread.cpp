#include "ll_thread.h"

ll_thread::ll_thread() //конструктор
{
    mtx=new QMutex; //создали мьютекс
    com=0; //команды/статуса нет
    mtx->lock(); //захват мьютекса
}

ll_thread::~ll_thread() //деструктор
{
    mtx->unlock();
    delete mtx;
}

void ll_thread::run()
{
    do
    {
        mtx->lock(); //попытка захвата мьютекса
        srand(clock()*random_sequence); //перенастройка генератора псевдослучайных чисел
        int r; //для имтации бурной деятельности
        switch (com)
        {
        case 1: //работать!
            r=rand()%8000;
            break;
        case 2: //пора завершать существование
            r=rand()%8000;
            break;
        default:
            r=0;
            break;
        }
        msleep(r);
        stch=r;
        switch (com) //формируем ответ
        {
        case 1: //была команда работать!
            com=3;
            break;
        case 2: //была команда завершать существование
            com=4;
            break;
        default:
            com=0;
            break;
        }
        emit status_upd(); //потоку есть что сообщить
    }
    while (com!=4); //пока не пришло время умирать

}
