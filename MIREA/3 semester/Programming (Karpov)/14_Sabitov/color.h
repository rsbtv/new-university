#ifndef COLOR_H
#define COLOR_H


class color
{
public:
    color();
    void SetRGBA(int r, int g, int b, int a=255);
    void GetRGBA(int &r, int &g, int &b, int &a);

protected:
    int red;
    int green;
    int blue;
    int alpha;//прозрачность
};

#endif // COLOR_H
