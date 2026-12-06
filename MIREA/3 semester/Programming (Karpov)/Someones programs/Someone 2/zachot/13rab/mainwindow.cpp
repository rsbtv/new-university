#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    fl_draw = false; // проверка изменения числа в Line edit
    setFixedSize(1000, 625); // установить ограничение по размеру окна

    ui->spinBox_kmin->hide();
    ui->spinBox_k_max->hide();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow:: paintEvent(QPaintEvent *) // рисование
{

}

void MainWindow::on_pushButton_draw_clicked() // для рисования
{
    QPainter painter(&ui->widget_Paint->im);

    QPen pen; // создали карандаш
    QBrush brush; // создали кисть

    if(x==0 ||y==0)
    {
        QMessageBox::warning(this,"","");
        return;
    }

    if(ui->radioButton->isChecked())
    {
        ui->widget_Paint->im.fill(0); // стирание
        repaint(); // рисование

        //лицо
        pen.setColor(QColor(245, 225, 125));
        pen.setWidth(7);
        pen.setStyle(Qt::SolidLine); //стиль
        painter.setPen(pen); //вручили карандаш художнику

        brush.setColor(QColor(240, 209, 55)); //цвет
        brush.setStyle(Qt::SolidPattern); // заливка
        painter.setBrush(brush); //вручили кисть художнику

        painter.drawEllipse(x-200/k,(y)-200/k,200*2/k,200*2/k);

        //глаза
        pen.setColor(Qt::black);
        pen.setWidth(7);
        pen.setStyle(Qt::SolidLine); //стиль
        painter.setPen(pen); //вручили карандаш художнику

        brush.setColor(Qt::black); //цвет
        brush.setStyle(Qt::SolidPattern); // заливка
        painter.setBrush(brush); //вручили кисть художнику

        painter.drawEllipse((x-25/k),(y-50/k),5/k,5/k);
        painter.drawEllipse((x+25/k),(y-50/k),5/k,5/k);

        //грустная улыбка
        pen.setColor(Qt::red);
        pen.setWidth(5);
        pen.setStyle(Qt::SolidLine); //стиль
        painter.setPen(pen); //вручили карандаш художнику
        brush.setColor(QColor(240, 209, 55)); //цвет
        brush.setStyle(Qt::SolidPattern); // заливка
        painter.setBrush(brush); //вручили кисть художнику
        painter.drawArc((x-100/2/k),(y+30),100/k,100/k,20*16,140*16);

    repaint(); // рисование
    }
    if (ui->radioButton_2->isChecked())
    {
        ui->widget_Paint->im.fill(0); // стирание
        repaint(); // рисование

        //лицо
        pen.setColor(QColor(245, 225, 125));
        pen.setWidth(7);
        pen.setStyle(Qt::SolidLine); //стиль
        painter.setPen(pen); //вручили карандаш художнику

        brush.setColor(QColor(240, 209, 55)); //цвет
        brush.setStyle(Qt::SolidPattern); // заливка
        painter.setBrush(brush); //вручили кисть художнику

        painter.drawEllipse((x)-200*k,(y)-200*k,200*2*k,200*2*k);

        //глаза
        pen.setColor(Qt::black);
        pen.setWidth(7);
        pen.setStyle(Qt::SolidLine); //стиль
        painter.setPen(pen); //вручили карандаш художнику

        brush.setColor(Qt::black); //цвет
        brush.setStyle(Qt::SolidPattern); // заливка
        painter.setBrush(brush); //вручили кисть художнику

        painter.drawEllipse((x-25*k),(y-50*k),5*k,5*k);
        painter.drawEllipse((x+25*k),(y-50*k),5*k,5*k);

        //грустная улыбка
        pen.setColor(Qt::red);
        pen.setWidth(5);
        pen.setStyle(Qt::SolidLine); //стиль
        painter.setPen(pen); //вручили карандаш художнику
        brush.setColor(QColor(240, 209, 55)); //цвет
        brush.setStyle(Qt::SolidPattern); // заливка
        painter.setBrush(brush); //вручили кисть художнику
        painter.drawArc((x-100/2*k),(y+30),100*k,100*k,20*16,140*16);

    repaint(); // рисование
    }
}

void MainWindow::on_pushButton_clear_clicked() // начинаем жизнь с нуля (стираем всё)
{
    ui->widget_Paint->im.fill(0); // стирание
    repaint(); // рисование
}


void MainWindow::on_spinBox_x_valueChanged(int arg1)
{
    x=arg1;
}

void MainWindow::on_spinBox_y_valueChanged(int arg1)
{
    y=arg1;
}

void MainWindow::on_spinBox_kmin_valueChanged(int arg1)
{
    k=arg1;
}

void MainWindow::on_spinBox_k_max_valueChanged(int arg1)
{
    k=arg1;
}

void MainWindow::on_radioButton_clicked()
{
    ui->spinBox_kmin->show();
    ui->spinBox_k_max->hide();
}

void MainWindow::on_radioButton_2_clicked()
{
    ui->spinBox_kmin->hide();
    ui->spinBox_k_max->show();
}
