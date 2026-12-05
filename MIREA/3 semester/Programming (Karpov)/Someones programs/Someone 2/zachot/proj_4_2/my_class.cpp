#include "my_class.h"

my_class::my_class() // конструктор
{
    cur_max = 0;
}

void my_class::add_elem(QString resource, QString password) // добавить элемент
{
    if (cur_max < 100)
    {
        res_mas[cur_max] = resource;
        pas_mas[cur_max] = password;

        cur_max++;
    }
    else
    {
        //QMessageBox::information(this, "Предупреждение" , "Достигнуто максимальное количество элементов" , QMessageBox::Ok);
    }
}

void my_class::delete_elem(int pos) // удалить элемент
{
    res_mas[pos] = "";
    pas_mas[pos] = "";


    for (int i = pos; i < 99; i++)
    {
        res_mas[i] = res_mas[i+1];
        pas_mas[i] = pas_mas[i+1];
    }

    cur_max--;
}

void my_class::change_elem(QString n_resource, QString n_password, int pos) // изменить элемент
{
    res_mas[pos] = n_resource;
    pas_mas[pos] = n_password;
}

QString my_class::get_elem_res(int el) // вернуть строку с ресурсом
{
    return res_mas[el];
}

QString my_class::get_elem_pass(int el) // вернуть строку с паролем
{
    return pas_mas[el];
}
