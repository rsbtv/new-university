#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    ui->widget->createIm();
    QImage image=ui->widget->getImg();
    QPainter painter(&image);
    int w=ui->widget->width();
    int h=ui->widget->height();
    QPen pen;
    pen.setWidth(1);
    pen.setColor(Qt::blue);
    pen.setStyle(Qt::SolidLine);

    QBrush brush;
    brush.setColor(Qt::blue);
    brush.setStyle(Qt::SolidPattern);

    painter.setPen(pen);
    painter.setBrush(brush);

    painter.drawRect(0,0,w,h);

    QPolygon triangle;
    triangle.append(QPoint(50,50));
    triangle.append(QPoint(100,150));
    triangle.append(QPoint(200,70));

    pen.setWidth(3);
    pen.setColor(Qt::green);

    brush.setColor(Qt::red);

    painter.setPen(pen);
    painter.setBrush(brush);

    painter.drawPolygon(triangle);

    ui->widget->setImg(image);
    ui->widget->repaint();
}
