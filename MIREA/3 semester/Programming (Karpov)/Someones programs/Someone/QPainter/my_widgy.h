#ifndef MY_WIDGY_H
#define MY_WIDGY_H

#include <QWidget>
#include <QPaintEvent>
#include <QImage>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QPolygon>
#include <math.h>
#include <QMainWindow>
#include <QDebug>

class my_widgy : public QWidget
{
    Q_OBJECT
public:
    explicit my_widgy(QWidget *parent = nullptr);

signals:

public:
    void paintEvent(QPaintEvent *event);

    void drawHouse();

    QImage img;

    double getB(double x1, double y1, double x2, double y2);

    double getK(double x1, double y1, double x2, double y2);

    double getLengthBetweenPonts(double x1, double y1, double x2, double y2);

    bool PolygonCollision(QPolygon first_poly, QPolygon second_poly, bool inversion=false);//функция проверки полигонов на совпадение

    int starsCount=300;

public slots:
};

#endif // MY_WIDGY_H
