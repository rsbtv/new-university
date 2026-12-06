#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    size=0;
    mas=nullptr;
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    summ m_s;
    Dialog m_d;
    m_d.exec();
    int s=0;

    if (m_d.getfl())//если окно не выдало ошибку (не было отменено)
    {
        m_d.getMas(size, mas);//получаем массив mas размера size

        m_s.set_array(size);//задаём кол-во точек

        for (int i=0; i<size;i++)//задаём координаты точкам
        {
            m_s.array[i].SetX(mas[i]);
        }

        s=m_s.sum(size);//рисуем изображение

        ui->label->setText(QString::number(s));

        m_s.del_array();//удаляем массив, чтобы не захламить память
    }
}
