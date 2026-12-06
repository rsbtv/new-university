#ifndef MY_WIDGET_H
#define MY_WIDGET_H

#include <QWidget>
#include <QPainter>

class My_Widget : public QWidget
{
    Q_OBJECT
public:
    explicit My_Widget(QWidget *parent = nullptr);
    QImage im;

signals:

public slots:

protected:
    void paintEvent(QPaintEvent *);

};

#endif // MY_WIDGET_H
