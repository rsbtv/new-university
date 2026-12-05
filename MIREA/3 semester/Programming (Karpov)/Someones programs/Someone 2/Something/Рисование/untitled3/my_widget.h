#ifndef MY_WIDGET_H
#define MY_WIDGET_H

#include <QWidget>
#include <QImage>
#include <QPainter>
#include <QPaintEvent>

class my_widget : public QWidget
{
    Q_OBJECT
public:
    explicit my_widget(QWidget *parent = nullptr);

    void paintEvent(QPaintEvent *event);
    QImage getImg() const;
    void setImg(const QImage &value);

    void createIm();

private:
    QImage img;

signals:

public slots:
};

#endif // MY_WIDGET_H
