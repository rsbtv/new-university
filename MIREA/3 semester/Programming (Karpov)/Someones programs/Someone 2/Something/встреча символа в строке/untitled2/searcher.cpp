#include "searcher.h"

searcher::searcher()
{

}

QString searcher::getStroka() const
{
    return stroka;
}

void searcher::setStroka(const QString &value)
{
    stroka = value;
}

int searcher::poisk(QString symb)
{
    int k=0;
    for (int i=0;i<stroka.length();i++)
    {
        if (stroka[i]==symb)
        {
            k+=1;
        }
    }
    return k;
}
