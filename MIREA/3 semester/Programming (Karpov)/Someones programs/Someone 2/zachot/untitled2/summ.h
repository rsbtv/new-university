#ifndef SUMM_H
#define SUMM_H

#include <op.h>
#include <math.h>

class summ
{
public:
    summ();

    int sum (int k);//cумма
    void set_array(int n_array);//сеттер
    void del_array();


    op *array;
};

#endif // SUMM_H
