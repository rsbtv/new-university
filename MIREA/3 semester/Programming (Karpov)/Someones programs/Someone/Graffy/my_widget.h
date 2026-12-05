#ifndef MY_WIDGET_H
#define MY_WIDGET_H

#include <QWidget>
#include <QPaintEvent>
#include <QPainter>
#include <QImage>

class my_widget : public QWidget
{
    Q_OBJECT
public:
    explicit my_widget(QWidget *parent = nullptr);

    void paintEvent(QPaintEvent *event);

    void setImage(const QImage &newImage);

    QImage img;

private:
//    QImage img;


signals:

};

#endif // MY_WIDGET_H
