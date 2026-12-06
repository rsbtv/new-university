#ifndef BRUSH_STYLE_H
#define BRUSH_STYLE_H
#include "color.h"


class brush_style:public color
{
public:
    brush_style();
    bool SetStyle(int s);
    int GetStyle(void);
protected:
    int my_st;
};

#endif // BRUSH_STYLE_H
