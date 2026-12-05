#ifndef PEN_H
#define PEN_H
#include "color.h"

class pen: public color
{
public:
    pen();
    bool SetStyle(int s);
    bool SetWidth (int w);
    int GetStyle();
    int GetWidth();
protected:
    int my_style;

    int my_width;
};

#endif // PEN_H
