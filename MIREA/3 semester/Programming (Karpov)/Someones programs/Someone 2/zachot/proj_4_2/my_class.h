#ifndef MY_CLASS_H
#define MY_CLASS_H

#include <QString>
#include <QMessageBox>

class my_class
{
public:
    my_class();

    void set_max(int n_m);
    void add_elem(QString resource, QString password);
    void change_elem(QString n_resource, QString n_password, int pos);
    void delete_elem(int pos);

    QString get_elem_res(int el);
    QString get_elem_pass(int el);

private:
    int cur_max;
    QString res_mas[10000];
    QString pas_mas[10000];


};

#endif // MY_CLASS_H
