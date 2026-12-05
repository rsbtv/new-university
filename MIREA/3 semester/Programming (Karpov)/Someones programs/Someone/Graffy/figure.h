#ifndef FIGURE_H
#define FIGURE_H

#include <QPainter>

class figure
{
public:
    figure();

    void setPainter(QPainter *newPainter);

    virtual void draw(){}; //функция рисования

protected:
    QPainter *painter=nullptr;
};

#endif // FIGURE_H
