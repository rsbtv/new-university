#ifndef PIXEL_H
#define PIXEL_H

#include "abstractrect.h"

class pixel : public abstractrect
{
public:
    pixel();

    void draw() override;
};

#endif // PIXEL_H
