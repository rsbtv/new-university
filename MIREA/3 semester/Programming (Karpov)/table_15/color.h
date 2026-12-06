#ifndef COLOR_H
#define COLOR_H


class color
{
public:
    color();
    bool SetCol(int r, int g, int b, int a);
    void GetCol(int &r, int &g, int &b, int &a);


protected:
    int red;
    int green;
    int blue;
    int alpha;

};

#endif // COLOR_H
