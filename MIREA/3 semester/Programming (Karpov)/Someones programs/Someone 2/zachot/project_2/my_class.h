#ifndef MY_CLASS_H
#define MY_CLASS_H

#include <QString>

class my_class
{
public:
    my_class();

    void set_str(QString n_str);

    void set_str2(QString n_str);

    bool search(QString str1, QString str2);

private:
    QString str1, str2;

};

#endif // MY_CLASS_H
