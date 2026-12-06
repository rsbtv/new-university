#ifndef MY_CLASS_H
#define MY_CLASS_H

#include <QString>

class my_class
{
public:

    my_class();

    void set_str(QString n_str); //присваивание строки

    void set_str2(QString n_str); //присваивание строки

    bool check(QString str1, QString str2); //функция проверки (bool, т.к. либо совпадают, либо нет)

private:
    QString str1, str2;

};

#endif // MY_CLASS_H
