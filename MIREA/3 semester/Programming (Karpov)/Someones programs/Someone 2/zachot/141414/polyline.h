#ifndef POLYLINE_H
#define POLYLINE_H

#include <tochka.h>
#include <math.h>

class polyline
{
public:
    polyline();

    int sum (int k);//cумма
    void set_array(int n_array);//сеттер
    void del_array();


    tochka *array;
};

#endif // POLYLINE_H
