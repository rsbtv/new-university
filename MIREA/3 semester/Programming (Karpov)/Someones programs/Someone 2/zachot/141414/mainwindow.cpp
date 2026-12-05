#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
MainWindow::MainWindow(QWidget *parent)://конструктор
    QMainWindow(parent),
    ui(new Ui::MainWindow)

{
    ui->setupUi(this);

    size=0;
    mas=nullptr;
}

MainWindow::~MainWindow()//деструктор
{
    delete ui;
}

void MainWindow::on_pushButton_ris_clicked()//рисуем
{
        polyline m_pl;
        Dialog_m m_d;
        m_d.exec();

        if (m_d.getfl())//если окно не выдало ошибку (не было отменено)
        {
            m_d.getMas(size, mas);//получаем массив mas размера size

            m_pl.set_array(size);//задаём кол-во точек

            for (int i=0; i<size;i++)//задаём координаты точкам
            {
                m_pl.array[i].SetX(mas[i]);
            }

            m_pl.sum(size);//рисуем изображение


            m_pl.del_array();//удаляем массив, чтобы не захламить память
        }
}

