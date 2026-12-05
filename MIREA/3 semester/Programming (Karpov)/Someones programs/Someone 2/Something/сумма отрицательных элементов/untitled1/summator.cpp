#include "summator.h"

summator::summator()
{
    mas_items=new int[COUNT];
}

int *summator::getMas_items() const
{
    return mas_items;
}

void summator::setMas_items(int *value)
{
    mas_items = value;
}

int summator::sum()
{
    int k=0;
    for (int i=0;i<COUNT;i++)
    {
        if (mas_items[i]<0 && mas_items[i]>=-100)
        {
            k+=mas_items[i];
        }
    }
    return k;
}
