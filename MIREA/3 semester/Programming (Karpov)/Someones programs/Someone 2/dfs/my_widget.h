#ifndef MY_WIDGET_H
#define MY_WIDGET_H

#include <QWidget>
#include <QPainter>

class my_widget : public QWidget
{
    Q_OBJECT
public:
    explicit my_widget(QWidget *parent = nullptr);//конструктор
    QImage im;//Изображение
    void create_im(int size_x, int size_y);//метод  создания изображения

signals:

public slots:

private:
    bool im_created;//признак созданности изображения
protected:
    void paintEvent(QPaintEvent *);//метод рисования



};

#endif // MY_WIDGET_H
