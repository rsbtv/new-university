#include "rect.h"

rect::rect()
{

}

void rect::draw()
{
    painter->drawRect(x, y, w, h);
}
