#ifndef DRAW_WIDGET_H
#define DRAW_WIDGET_H

#include <QWidget>
#include <QPainter>
class draw_widget : public QWidget
{
    Q_OBJECT
public:
    explicit draw_widget(QWidget *parent = nullptr);
    QImage im;
    void create_im(int size_x, int size_y);
private:
    bool im_created;
signals:

public slots:
protected:
    void paintEvent(QPaintEvent*);
};

#endif // DRAW_WIDGET_H
