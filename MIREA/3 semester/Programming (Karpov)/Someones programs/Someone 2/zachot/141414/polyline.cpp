#include "polyline.h"

polyline::polyline()//конструктор
{

}

void polyline::set_array(int n_array)
{
    array = new tochka[n_array];
}

void polyline::del_array()
{
    delete [] array;
}

int polyline::sum(int k)
{
    int * arr;

    arr = new int[k];//создайм массив точек

    for (int i=0;i<k;i++)
    {
        arr[i]=array[i].GetX();//задаём переменную х точке
    }

    int sum=0;
    for (int i=0;i<k;i++)
    {

        if (abs(arr[i]) % 2 == 0)
        {
            sum+=arr[i];
        }

    }
    return sum;
}
