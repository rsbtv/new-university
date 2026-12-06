#ifndef SEARCHER_H
#define SEARCHER_H
#include <QString>


class searcher
{
public:
    searcher();

    QString getStroka() const;
    void setStroka(const QString &value);

    int poisk(QString symb);

private:
    QString stroka;
};

#endif // SEARCHER_H
