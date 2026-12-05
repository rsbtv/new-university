#include "summator.h"
#include "mainwindow.h"

summator::summator()
{
    COUNT = 0;
    mas_items=new int[COUNT];

}

summator::~summator()
{
}

int *summator::getMas_items() const
{
    return mas_items;
}

void summator::setMas_items(int *value)
{
    mas_items = value;
}

int summator::getKol()
{
    return COUNT;
}

void summator::setKol(int n_count)
{
    COUNT=n_count;
}

int summator::sum()
{
    int k=0;
    for (int i=0;i<COUNT;i++)
    {

        if (abs(mas_items[i]) % 2 == 0)
        {
            k+=mas_items[i];
        }

    }
    return k;
}

