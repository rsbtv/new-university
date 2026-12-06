#include "table.h"

Table::Table()
    : data(nullptr)
    , size(0)
{
}

void Table::resize(int newSize)
{
    int *newData = new int[newSize];
    if (newSize > size)
    {
        for (int i = 0; i < size; i++)
            newData[i] = data[i];
        for (int i = size; i < newSize; i++)
            newData[i] = 0;
    }
    else
    {
        for (int i = 0; i < newSize; i++)
            newData[i] = data[i];
    }
    delete data;
    data = newData;
    size = newSize;
}
