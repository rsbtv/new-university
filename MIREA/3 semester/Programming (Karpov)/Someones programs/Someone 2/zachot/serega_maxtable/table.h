#ifndef TABLE_H
#define TABLE_H

#include <QDebug>

class Table
{
public:
    Table();

    void resize(int newSize);

private:
    int *data;
    int size;
};

#endif // TABLE_H
