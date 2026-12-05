#include "op.h"

op::op()//консттруктор
{
    x=0;
}

void op::SetX(int new_x)
{
    x=new_x;
}

int op::GetX()
{
    return x;
}
