#include "my_class.h"

my_class::my_class() // конструктор
{
    str1 = "";
    str2 = "";
}

void my_class::set_str(QString n_str) // задание строки внутри класса
{
    str1 = n_str;
}

void my_class::set_str2(QString n_str) // задание строки внутри класса
{
    str2 = n_str;
}

bool my_class::search(QString str1, QString str2)
{
            if (str1==str2)
            {
                return true;
            }
            else {
                return false;
            }

}
