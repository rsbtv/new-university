#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QColorDialog"
#include "my_rect.h"
#include "circle.h"
#include "ellipse.h"
#include "arc.h"
#include "polyline.h"
#include "dialog_table.h"
#include "polygon.h"

MainWindow::MainWindow(QWidget *parent) //конструктор
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->widget->create_im(ui->widget->width(),ui->widget->height());
    on_comboBox_figure_activated(0);
    //    on_comboBox_penStyle_activated(1);
    r_pen = 0;
    g_pen = 0;
    b_pen = 0;
    a_pen = 255;
    r_brush = 0;
    g_brush = 0;
    b_brush = 0;
    a_brush = 255;
    this->setWindowTitle("Графический редактор");

    ui->lineEdit_X->setMaxLength(3);
    ui->lineEdit_X_2->setMaxLength(3);
    ui->lineEdit_Y_2->setMaxLength(3);
    ui->lineEdit_Y->setMaxLength(3);


    //инициализация массивов
    mas_x[0] = 0;
    mas_x[1] = 787;

    mas_y[0] = 0;
    mas_y[1] = 578;

    mas_lenghtAngle[0] = 0;


}

MainWindow::~MainWindow() //деструктор
{
    delete ui;
}


void MainWindow::on_pushButton_draw_clicked() //нажата кнопка нарисовать
{
    int index = ui->comboBox_figure->currentIndex();

    switch (index)
    {
    case 0: // выбрана фигура пиксель
    {

        int x,y;
        QString str;
        bool fl;
        pixel my_pixel;

        str.clear();
        str.append(ui->lineEdit_X->text());
        x = str.toInt(&fl);
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y->text());
            y=str.toInt(&fl);
        }

        //color
        if(fl && my_pixel.SetXY(x,y) && x>=0 && x<=787 && y>=0 && y<=578)
        {
            if (penColor.isValid())//если цвет выбран
            {
                my_pixel.SetRGBA(r_pen,g_pen,b_pen,a_pen);
                my_pixel.SetXY(x,y);
                my_pixel.draw(ui->widget->im);
                repaint();
            }
            else {
                    my_pixel.SetRGBA(0,0,0,255);
                    my_pixel.SetXY(x,y);
                    my_pixel.draw(ui->widget->im);
                    repaint();
            }
        }
        else
        {
            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения", QMessageBox::Ok);  //злобно (добро) ругательное сообщение
        }
        break;
    }
    case 1: // выбрана фигура линия
    {


        int x_1,y_1,x_2,y_2;
        QString str;
        bool fl;
        line line;

        str.clear();
        str.append(ui->lineEdit_X->text());
        x_1 = str.toInt(&fl);
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y->text());
            y_1 = str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_X_2->text());
            x_2 = str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y_2->text());
            y_2 = str.toInt(&fl);
        }

        //color
        if(fl && line.start.SetXY(x_1,y_1) && line.end.SetXY(x_2,y_2) && x_1>=0 && x_1<=787 && y_1>=0 && y_1<=578 && x_2>=0 && x_2<=787 && y_2>=0 && y_2<=578)
        {

            int a,r,g,b;
            QColor color;
            color.getRgb(&r,&g,&b,&a);
            line.mpen.SetWidth(ui->horizontalSlider->value());
            line.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());

            //            if (ui->comboBox_penStyle->currentIndex() != 0) //если выбран стиль границы (кроме "нет линии"), тогда спрашиваем цвет
            //            {
            //                color=QColorDialog::getColor(Qt::black, this, "Выберите цвет линии", QColorDialog::ShowAlphaChannel);
            //                color.getRgb(&r,&g,&b,&a);
            //            }
            if (penColor.isValid())//если цвет выбран
            {
                line.mpen.SetRGBA(r_pen,g_pen,b_pen,a_pen);

                line.start.SetXY(x_1, y_1);
                line.end.SetXY(x_2, y_2);
                line.draw(ui->widget->im);
                repaint();
            }
            else {
                line.SetRGBA(0,0,0,255);
                line.start.SetXY(x_1,y_1);
                line.end.SetXY(x_2,y_2);
                line.draw(ui->widget->im);
                repaint();            }

        }
        else
        {
            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения", QMessageBox::Ok);//злобно (добро) ругательное сообщение
        }
        break;
    }
    case 2: // выбрана фигура прямоугольник
    {

        int x,y,x1,y1;
        QString str;
        bool fl;
        my_rect rectangle;

        str.clear();
        str.append(ui->lineEdit_X->text());
        x=str.toInt(&fl);
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y->text());
            y=str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_X_2->text());
            x1=str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y_2->text());
            y1=str.toInt(&fl);
        }

        //color
        if(fl)
        {
            int r,g,b,a;
            QColor color;
            color.getRgb(&r,&g,&b,&a);
            rectangle.mpen.SetWidth(ui->horizontalSlider->value());
            rectangle.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());

            //            if (ui->comboBox_penStyle->currentIndex()!=0) //если выбран стиль границы (кроме "нет линии"), тогда спрашиваем цвет
            //            {
            //                ui->horizontalSlider->show();
            //                ui->label_width->show();
            //                color=QColorDialog::getColor(Qt::black, this, "Выберите цвет границы",QColorDialog::ShowAlphaChannel);
            //                color.getRgb(&r,&g,&b,&a);
            //            }
            if ( x>=0 && x<=787 && y>=0 && y<=578 && x1>=0 && x1<=787 && y1>=0 && y1<=578)//если цвет выбран
            {
                rectangle.mpen.SetRGBA(r_pen,g_pen,b_pen,a_pen);
                rectangle.mbrush.SetStyle(ui->comboBox_brushStyle->currentIndex());

                //                if (ui->comboBox_brushStyle->currentIndex()!=0)//если выбран стиль заливки (кроме "нет заливки"), тогда спрашиваем цвет
                //                {
                //                    color = QColorDialog::getColor(Qt::black, this, "Выберите цвет заливки",QColorDialog::ShowAlphaChannel);

                //                    color.getRgb(&r,&g,&b,&a);
                //                }
                //ЦВЕТ ЗАЛИВКИ СДЕЛАТЬ
                if (brushColor.isValid())//если цвет выбран
                {
                    rectangle.mbrush.SetRGBA(r_brush,g_brush,b_brush,a_brush);

                    rectangle.top_left.SetXY(x,y);
                    rectangle.bottom_right.SetXY(x1,y1);
                    rectangle.draw(ui->widget->im);
                    repaint();
                }
                else {
                    rectangle.mbrush.SetRGBA(0,0,0,255);

                    rectangle.top_left.SetXY(x,y);
                    rectangle.bottom_right.SetXY(x1,y1);
                    rectangle.draw(ui->widget->im);
                    repaint();                }
            }
            repaint();
//            else {
//                QMessageBox::information(this, "Ошибка", "Выберите цвет", QMessageBox::Ok);
//            }

        }
        else
        {
            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения");//злобно (добро) ругательное сообщение
        }
        break;
    }
    case 3: // выбрана фигура круг
    {

        int x,y,rad;
        QString str;
        bool fl;
        circle m_circle;

        str.clear();
        str.append(ui->lineEdit_X->text());
        x=str.toInt(&fl);
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y->text());
            y=str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_X_2->text());
            rad = str.toInt(&fl);
        }


        //color
        if(fl)
        {
            int a,r,g,b;
            QColor color;
            color.getRgb(&r,&g,&b,&a);
            m_circle.mpen.SetWidth(ui->horizontalSlider->value());
            m_circle.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());

            //           if (ui->comboBox_penStyle->currentIndex()!=0) //если выбран стиль границы (кроме "нет линии"), тогда спрашиваем цвет
            //            {
            //                ui->horizontalSlider->show();
            //                ui->label_width->show();
            //                color=QColorDialog::getColor(Qt::black, this, "Выберите цвет границы",QColorDialog::ShowAlphaChannel);
            //                color.getRgb(&r,&g,&b,&a);
            //            }
            if (x>=0 && x<=787 && y>=0 && y<=578 && rad>0)//если цвет выбран
            {
                m_circle.mpen.SetRGBA(r_pen,g_pen,b_pen,a_pen);
                m_circle.mbrush.SetStyle(ui->comboBox_brushStyle->currentIndex());

                //                if (ui->comboBox_brushStyle->currentIndex()!=0)//если выбран стиль заливки (кроме "нет заливки"), тогда спрашиваем цвет
                //                {
                //                    color = QColorDialog::getColor(Qt::black, this, "Выберите цвет заливки",QColorDialog::ShowAlphaChannel);

                //                    color.getRgb(&r,&g,&b,&a);
                //                }
                if (brushColor.isValid())//если цвет выбран
                {
                    m_circle.mbrush.SetRGBA(r_brush,g_brush,b_brush,a_brush);

                    m_circle.start.SetXY(x,y);
                    m_circle.SetRad(rad);

                    m_circle.draw(ui->widget->im);
                    repaint();
                }
                else {
                    m_circle.mbrush.SetRGBA(0,0,0,255);

                    m_circle.start.SetXY(x,y);
                    m_circle.SetRad(rad);

                    m_circle.draw(ui->widget->im);
                    repaint();                }
            }
            else {
                QMessageBox::information(this, "Ошибка", "Введены некорректные значения", QMessageBox::Ok);
            }
        }
        else
        {
            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения", QMessageBox::Ok);//злобно (добро) ругательное сообщение
        }
        break;
    }
    case 4: // выбрана фигура эллипс
    {

        int x,y,rad_1,rad_2;
        QString str;
        bool fl;
        ellipse m_ellipse;

        str.clear();
        str.append(ui->lineEdit_X->text());
        x=str.toInt(&fl);
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y->text());
            y=str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_X_2->text());
            rad_1 = str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y_2->text());
            rad_2 = str.toInt(&fl);
        }


        //color
        if(fl && m_ellipse.start.SetXY(x,y) && m_ellipse.SetRad1(rad_1) && m_ellipse.SetRad2(rad_2))
        {
            int a,r,g,b;
            QColor color;
            color.getRgb(&r,&g,&b,&a);
            m_ellipse.mpen.SetWidth(ui->horizontalSlider->value());
            m_ellipse.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());

            //            if (ui->comboBox_penStyle->currentIndex()!=0) //если выбран стиль границы (кроме "нет линии"), тогда спрашиваем цвет
            //            {
            //                color=QColorDialog::getColor(Qt::black, this, "Выберите цвет границы",QColorDialog::ShowAlphaChannel);
            //                color.getRgb(&r,&g,&b,&a);
            //            }
            if ( x>=0 && x<=787 && y>=0 && y<=578 && rad_1>0 && rad_2>0)//если цвет выбран
            {
                m_ellipse.mpen.SetRGBA(r_pen,g_pen,b_pen,a_pen);
                m_ellipse.mbrush.SetStyle(ui->comboBox_brushStyle->currentIndex());

                //                if (ui->comboBox_brushStyle->currentIndex()!=0)//если выбран стиль заливки (кроме "нет заливки"), тогда спрашиваем цвет
                //                {
                //                    color = QColorDialog::getColor(Qt::black, this, "Выберите цвет заливки",QColorDialog::ShowAlphaChannel);

                //                    color.getRgb(&r,&g,&b,&a);
                //                }
                if (brushColor.isValid())//если цвет выбран
                {
                    m_ellipse.mbrush.SetRGBA(r_brush,g_brush,b_brush,a_brush);

                    m_ellipse.start.SetXY(x,y);
                    m_ellipse.SetR(rad_1,rad_2);

                    m_ellipse.draw(ui->widget->im);
                    repaint();

                }
                else {
                    m_ellipse.mbrush.SetRGBA(0,0,0,255);

                    m_ellipse.start.SetXY(x,y);
                    m_ellipse.SetR(rad_1,rad_2);

                    m_ellipse.draw(ui->widget->im);
                    repaint();                }
            }
//            else {
//                QMessageBox::information(this, "Ошибка", "Выберите цвет", QMessageBox::Ok);
//            }


        }
        else
        {
            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения", QMessageBox::Ok);//злобно (добро) ругательное сообщение
        }
        break;
    }
    case 5: // выбрана фигура дуга
    {

        int x,y,rad_1,rad_2,startA,spanA;
        QString str;
        bool fl;
        arc m_arc;

        str.clear();
        str.append(ui->lineEdit_X->text());
        x=str.toInt(&fl);
        if (fl && x>=mas_x[0] && x<=mas_x[1])
        {
            str.clear();
            str.append(ui->lineEdit_Y->text());
            y = str.toInt(&fl);
        }
        else
        {
            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения");//злобно (добро) ругательное сообщение

        }
        if (fl && y>=mas_y[0] && y<=mas_y[1])
        {
            str.clear();
            str.append(ui->lineEdit_X_2->text());
            rad_1 = str.toInt(&fl);
        }
        else
        {
            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения");//злобно (добро) ругательное сообщение

        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_Y_2->text());
            rad_2 = str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_angle->text());
            startA = str.toInt(&fl);
        }
        if (fl)
        {
            str.clear();
            str.append(ui->lineEdit_lenghtAngle->text());
            spanA = str.toInt(&fl);
        }



        //color
        if(fl && spanA > 0)
        {
            int a,r,g,b;
            QColor color;
            color.getRgb(&r,&g,&b,&a);
            m_arc.mpen.SetWidth(ui->horizontalSlider->value());
            m_arc.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());

            //            if (ui->comboBox_penStyle->currentIndex()!=0) //если выбран стиль границы (кроме "нет линии"), тогда спрашиваем цвет
            //            {
            //                color=QColorDialog::getColor(Qt::black, this, "Выберите цвет линии",QColorDialog::ShowAlphaChannel);
            //                color.getRgb(&r,&g,&b,&a);
            //            }
            if (penColor.isValid())//если цвет выбран
            {
                m_arc.mpen.SetRGBA(r_pen,g_pen,b_pen,a_pen);

                m_arc.start.SetXY(x,y);
                m_arc.rad_ellipse.SetR(rad_1,rad_2);
                m_arc.SetAngles(startA,spanA);
                m_arc.draw(ui->widget->im);
                repaint();
            }
            else {
                m_arc.mpen.SetRGBA(0,0,0,255);

                m_arc.start.SetXY(x,y);
                m_arc.rad_ellipse.SetR(rad_1,rad_2);
                m_arc.SetAngles(startA,spanA);
                m_arc.draw(ui->widget->im);
                repaint();            }


        }
        else
        {
            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения");//злобно (добро) ругательное сообщение
        }
        break;
    }
    case 6: // выбрана фигура ломаная
    {

        polyline m_lom;
        dialog_table m_table;
        m_table.exec();
        int a,r,g,b;
        QColor color;
        color.getRgb(&r,&g,&b,&a);


        if (m_table.GetExitFlag())
        {
            m_table.GetMas(arr,size);

            m_lom.SetPoints(size);

            for (int i = 0; i < size; i++)
            {
                m_lom.points[i].SetX(arr[i]);
                m_lom.points[i].SetY(arr[i+size]);
            }


            m_lom.mpen.SetWidth(ui->horizontalSlider->value());
            m_lom.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());

            //            if (ui->comboBox_penStyle->currentIndex()!=0) //если выбран стиль границы (кроме "нет линии"), тогда спрашиваем цвет
            //            {
            //                color=QColorDialog::getColor(Qt::black, this, "Выберите цвет линии",QColorDialog::ShowAlphaChannel);
            //                color.getRgb(&r,&g,&b,&a);
            //            }
            if (penColor.isValid())//если цвет выбран
            {
                m_lom.mpen.SetRGBA(r_pen, g_pen, b_pen, a_pen);
                m_lom.mpen.SetWidth(ui->horizontalSlider->value());
                m_lom.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());
                m_lom.draw(ui->widget->im, size);
                repaint();
            }
            else {
                m_lom.mpen.SetRGBA(0,0,0,255);
                m_lom.mpen.SetWidth(ui->horizontalSlider->value());
                m_lom.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());
                m_lom.draw(ui->widget->im, size);
                repaint();            }
        }

        break;
    }
    case 7: // выбрана фигура многоугольник
    {

        polygon m_polygon;
        dialog_table m_table;
        m_table.exec();
        int a,r,g,b;
        QColor color;
        color.getRgb(&r,&g,&b,&a);


        if (m_table.GetExitFlag())
        {
            m_table.GetMas(arr,size);

            m_polygon.SetPoints(size);

            for (int i = 0; i < size; i++)
            {
                m_polygon.points[i].SetX(arr[i]);
                m_polygon.points[i].SetY(arr[i+size]);
            }


            m_polygon.mpen.SetWidth(ui->horizontalSlider->value());
            m_polygon.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());

            //            if (ui->comboBox_penStyle->currentIndex()!=0) //если выбран стиль границы (кроме "нет линии"), тогда спрашиваем цвет
            //            {
            //                color=QColorDialog::getColor(Qt::black, this, "Выберите цвет линии",QColorDialog::ShowAlphaChannel);
            //                color.getRgb(&r,&g,&b,&a);
            //            }
//            if (ui->comboBox_penStyle->currentIndex()==0)//если цвет выбран
//            {
                m_polygon.mpen.SetRGBA(r_pen,g_pen,b_pen,a_pen);
                m_polygon.mbrush.SetStyle(ui->comboBox_brushStyle->currentIndex());

                //                if (ui->comboBox_brushStyle->currentIndex()!=0)//если выбран стиль заливки (кроме "нет заливки"), тогда спрашиваем цвет
                //                {
                //                    color = QColorDialog::getColor(Qt::black, this, "Выберите цвет заливки",QColorDialog::ShowAlphaChannel);

                //                    color.getRgb(&r,&g,&b,&a);
                //                }
                if (brushColor.isValid())//если цвет выбран
                {
                    m_polygon.mbrush.SetRGBA(r_brush,g_brush,b_brush,a_brush);
                    m_polygon.mpen.SetRGBA(r, g, b, a);
                    m_polygon.mpen.SetWidth(ui->horizontalSlider->value());
                    m_polygon.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());
                    m_polygon.draw(ui->widget->im, size);
                    repaint();

                }
                else {
                    m_polygon.mbrush.SetRGBA(0,0,0,255);
                    m_polygon.mpen.SetRGBA(r, g, b, a);
                    m_polygon.mpen.SetWidth(ui->horizontalSlider->value());
                    m_polygon.mpen.SetStyle(ui->comboBox_penStyle->currentIndex());
                    m_polygon.draw(ui->widget->im, size);
                    repaint();
                }
//            }
//            else {
//                QMessageBox::information(this, "Ошибка", "Выберите цвет", QMessageBox::Ok);
//            }
        }


        break;
    }
    default:
        break;
    }
}


void MainWindow::on_comboBox_figure_activated(int index) //комбобокс с выбором фигуры
{
    if (index == 0) //пиксель
    {
        ui->label_sliderValue->hide();
        ui->label_X_2->hide();
        ui->label_Y_2->hide();
        ui->label_width->hide();
        ui->label_penStyle->hide();
        ui->label_brushStyle->hide();
        ui->lineEdit_X_2->hide();
        ui->lineEdit_Y_2->hide();
        ui->horizontalSlider->hide();
        ui->comboBox_penStyle->hide();
        ui->comboBox_brushStyle->hide();

        ui->label_angle->hide();
        ui->label_lenght->hide();
        ui->lineEdit_angle->hide();
        ui->lineEdit_lenghtAngle->hide();

        ui->label_X->show();
        ui->label_Y->show();
        ui->lineEdit_X->show();
        ui->lineEdit_Y->show();

        ui->pushButton_penColor->setText("Цвет пикселя");
        ui->pushButton_brushColor->hide();

        ui->pushButton_draw->setText("Нарисовать");

        ui->pushButton_clearParam->show();

    }
    else if (index == 1) //линия
    {
        ui->label_sliderValue->show();

        ui->comboBox_penStyle->setCurrentIndex(1);

        on_comboBox_penStyle_activated(1);

        ui->label_X_2->show();
        ui->label_X_2->setText("X2");
        ui->label_Y_2->show();
        ui->label_Y_2->setText("Y2");

        ui->label_width->show();
        ui->label_penStyle->show();
        ui->label_brushStyle->hide();
        ui->lineEdit_X_2->show();
        ui->lineEdit_Y_2->show();
        ui->horizontalSlider->show();
        ui->comboBox_penStyle->show();
        ui->horizontalSlider->setMinimum(1);
        ui->label_brushStyle->hide();
        ui->comboBox_brushStyle->hide();

        ui->label_angle->hide();
        ui->label_lenght->hide();
        ui->lineEdit_angle->hide();
        ui->lineEdit_lenghtAngle->hide();

        ui->label_X->show();
        ui->label_Y->show();
        ui->lineEdit_X->show();
        ui->lineEdit_Y->show();

        ui->label_penStyle->setText("Стиль линии");
        ui->label_width->setText("Толщина линии");

        ui->pushButton_penColor->setText("Цвет линии");
        ui->pushButton_brushColor->hide();

        ui->pushButton_draw->setText("Нарисовать");

        ui->pushButton_clearParam->show();



    }
    else if (index == 2) //прямоугольник
    {
        ui->label_sliderValue->show();

        ui->comboBox_penStyle->setCurrentIndex(1);

        on_comboBox_penStyle_activated(1);

        ui->comboBox_brushStyle->setCurrentIndex(1);

        on_comboBox_brushStyle_activated(1);

        ui->label_X_2->setText("X2");
        ui->label_X_2->show();
        ui->label_Y_2->show();
        ui->label_Y_2->setText("Y2");

        ui->label_width->show();
        ui->label_penStyle->show();
        ui->label_brushStyle->show();
        ui->lineEdit_X_2->show();
        ui->lineEdit_Y_2->show();
        ui->horizontalSlider->show();
        ui->comboBox_penStyle->show();
        ui->horizontalSlider->setMinimum(1);
        ui->label_brushStyle->show();
        ui->comboBox_brushStyle->show();

        ui->label_angle->hide();
        ui->label_lenght->hide();
        ui->lineEdit_angle->hide();
        ui->lineEdit_lenghtAngle->hide();

        ui->label_X->show();
        ui->label_Y->show();
        ui->lineEdit_X->show();
        ui->lineEdit_Y->show();

        ui->label_penStyle->setText("Стиль обводки");
        ui->label_width->setText("Толщина обводки");

        ui->pushButton_penColor->setText("Цвет обводки");
        ui->pushButton_brushColor->show();

        ui->pushButton_draw->setText("Нарисовать");

        ui->pushButton_clearParam->show();


    }
    else if (index == 3) //круг
    {
        ui->label_sliderValue->show();

        ui->comboBox_penStyle->setCurrentIndex(1);

        on_comboBox_penStyle_activated(1);

        ui->comboBox_brushStyle->setCurrentIndex(1);

        on_comboBox_brushStyle_activated(1);

        ui->label_Y_2->hide();
        ui->label_X_2->show();
        ui->label_X_2->setText("R");
        ui->label_width->show();
        ui->label_penStyle->show();
        ui->label_brushStyle->show();
        ui->lineEdit_X_2->show();
        ui->lineEdit_Y_2->hide();
        ui->horizontalSlider->show();
        ui->comboBox_penStyle->show();
        ui->horizontalSlider->setMinimum(1);
        ui->label_brushStyle->show();
        ui->comboBox_brushStyle->show();

        ui->label_angle->hide();
        ui->label_lenght->hide();
        ui->lineEdit_angle->hide();
        ui->lineEdit_lenghtAngle->hide();

        ui->label_X->show();
        ui->label_Y->show();
        ui->lineEdit_X->show();
        ui->lineEdit_Y->show();

        ui->label_penStyle->setText("Стиль обводки");
        ui->label_width->setText("Толщина обводки");

        ui->pushButton_penColor->setText("Цвет обводки");
        ui->pushButton_brushColor->show();

        ui->pushButton_draw->setText("Нарисовать");

        ui->pushButton_clearParam->show();


    }
    else if (index == 4) //эллипс
    {
        ui->label_sliderValue->show();

        ui->comboBox_penStyle->setCurrentIndex(1);

        on_comboBox_penStyle_activated(1);

        ui->comboBox_brushStyle->setCurrentIndex(1);

        on_comboBox_brushStyle_activated(1);

        ui->label_Y_2->hide();
        ui->label_X_2->show();
        ui->label_X_2->setText("R1");
        ui->label_Y_2->show();
        ui->label_width->show();
        ui->label_penStyle->show();
        ui->label_brushStyle->show();
        ui->lineEdit_X_2->show();
        ui->lineEdit_Y_2->show();
        ui->label_Y_2->setText("R2");
        ui->horizontalSlider->show();
        ui->comboBox_penStyle->show();
        ui->horizontalSlider->setMinimum(1);
        ui->label_brushStyle->show();
        ui->comboBox_brushStyle->show();

        ui->label_angle->hide();
        ui->label_lenght->hide();
        ui->lineEdit_angle->hide();
        ui->lineEdit_lenghtAngle->hide();

        ui->label_X->show();
        ui->label_Y->show();
        ui->lineEdit_X->show();
        ui->lineEdit_Y->show();

        ui->label_penStyle->setText("Стиль обводки");
        ui->label_width->setText("Толщина обводки");

        ui->pushButton_penColor->setText("Цвет обводки");
        ui->pushButton_brushColor->show();

        ui->pushButton_draw->setText("Нарисовать");

        ui->pushButton_clearParam->show();



    }
    else if (index == 5) //дуга
    {
        ui->label_sliderValue->show();

        ui->comboBox_penStyle->setCurrentIndex(1);

        on_comboBox_penStyle_activated(1);

        ui->label_Y_2->hide();
        ui->label_X_2->show();
        ui->label_X_2->setText("R1");
        ui->label_Y_2->show();
        ui->label_width->show();
        ui->label_penStyle->show();
        ui->label_brushStyle->show();
        ui->lineEdit_X_2->show();
        ui->lineEdit_Y_2->show();
        ui->label_Y_2->setText("R2");
        ui->horizontalSlider->show();
        ui->comboBox_penStyle->show();
        ui->horizontalSlider->setMinimum(1);
        ui->label_brushStyle->hide();
        ui->comboBox_brushStyle->hide();

        ui->label_angle->show();
        ui->label_lenght->show();
        ui->lineEdit_angle->show();
        ui->lineEdit_lenghtAngle->show();

        ui->label_X->show();
        ui->label_Y->show();
        ui->lineEdit_X->show();
        ui->lineEdit_Y->show();

        ui->label_penStyle->setText("Стиль дуги");
        ui->label_width->setText("Толщина дуги");

        ui->pushButton_penColor->setText("Цвет линии");
        ui->pushButton_brushColor->hide();

        ui->pushButton_draw->setText("Нарисовать");

        ui->pushButton_clearParam->show();


    }
    else if (index == 6) //ломанная
    {
        ui->label_sliderValue->show();

        ui->comboBox_penStyle->setCurrentIndex(1);

        on_comboBox_penStyle_activated(1);

        ui->label_X->hide();
        ui->label_Y->hide();
        ui->label_X_2->hide();
        ui->label_Y_2->hide();
        ui->label_angle->hide();
        ui->label_brushStyle->hide();
        ui->label_lenght->hide();

        ui->lineEdit_X->hide();
        ui->lineEdit_Y->hide();
        ui->lineEdit_X_2->hide();
        ui->lineEdit_Y_2->hide();

        ui->label_angle->hide();
        ui->label_lenght->hide();

        ui->lineEdit_lenghtAngle->hide();
        ui->lineEdit_angle->hide();

        ui->comboBox_brushStyle->hide();
        ui->comboBox_penStyle->show();
        ui->label_penStyle->show();

        ui->label_penStyle->setText("Стиль линии");
        ui->label_width->setText("Толщина линии");

        ui->pushButton_penColor->setText("Цвет линии");
        ui->pushButton_brushColor->hide();

        ui->pushButton_draw->setText("Координаты");

        ui->pushButton_clearParam->hide();



    }
    else if (index == 7) //многоугольник
    {
        ui->label_sliderValue->show();

        ui->comboBox_penStyle->setCurrentIndex(1);

        on_comboBox_penStyle_activated(1);

        ui->comboBox_brushStyle->setCurrentIndex(1);

        on_comboBox_brushStyle_activated(1);

        ui->label_X->hide();
        ui->label_Y->hide();
        ui->label_X_2->hide();
        ui->label_Y_2->hide();
        ui->label_angle->hide();
        ui->label_brushStyle->show();
        ui->label_lenght->hide();

        ui->lineEdit_X->hide();
        ui->lineEdit_Y->hide();
        ui->lineEdit_X_2->hide();
        ui->lineEdit_Y_2->hide();

        ui->label_angle->hide();
        ui->label_lenght->hide();

        ui->lineEdit_lenghtAngle->hide();
        ui->lineEdit_angle->hide();

        ui->comboBox_brushStyle->show();

        ui->comboBox_penStyle->show();
        ui->label_penStyle->show();
        ui->label_width->show();
        ui->horizontalSlider->show();

        ui->label_penStyle->setText("Стиль обводки");
        ui->label_width->setText("Толщина обводки");

        ui->pushButton_penColor->setText("Цвет обводки");
        ui->pushButton_brushColor->show();

        ui->pushButton_draw->setText("Координаты");

        ui->pushButton_clearParam->hide();



    }
}


void MainWindow::on_comboBox_penStyle_activated(int index) //комбобокс с выбором стиля линии
{
    if (index == 0 && ui->comboBox_figure->currentIndex() == 1)
    {
        ui->horizontalSlider->hide();
        ui->label_width->hide();
        ui->label_sliderValue->hide();
        ui->pushButton_penColor->hide();
        ui->pushButton_draw->hide();

    }

    else if (index == 0)
    {
            ui->horizontalSlider->hide();
            ui->label_width->hide();
            ui->label_sliderValue->hide();
            ui->pushButton_penColor->hide();
}
    else
    {
        ui->pushButton_penColor->show();
        ui->pushButton_draw->show();
        ui->horizontalSlider->show();
        ui->label_width->show();
        ui->label_sliderValue->show();
        ui->pushButton_penColor->show();
    }
}


void MainWindow::on_pushButton_clear_clicked() //кнопка очистить
{
    ui->widget->im.fill(0);
    repaint();
}





void MainWindow::on_horizontalSlider_valueChanged(int value) //изменено значение в ползунке толщины
{
    value = ui->horizontalSlider->value();
    ui->label_sliderValue->setNum(value);
}


void MainWindow::on_pushButton_penColor_clicked() //Нажата кнопка выбора цвета линии
{

    int figure = ui->comboBox_figure->currentIndex();
    if (figure == 0)
    {
        penColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет пикселя", QColorDialog::ShowAlphaChannel);


        penColor.getRgb(&r_pen, &g_pen, &b_pen, &a_pen);

    }
    else if (figure == 1)
    {
        penColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет линии", QColorDialog::ShowAlphaChannel);

        penColor.getRgb(&r_pen, &g_pen, &b_pen, &a_pen);
    }
    else if (figure == 2)
    {
        penColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет обводки", QColorDialog::ShowAlphaChannel);

        penColor.getRgb(&r_pen, &g_pen, &b_pen, &a_pen);
    }
    else if (figure == 3)
    {
        penColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет обводки", QColorDialog::ShowAlphaChannel);

        penColor.getRgb(&r_pen, &g_pen, &b_pen, &a_pen);
    }
    else if (figure == 4)
    {
        penColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет обводки", QColorDialog::ShowAlphaChannel);
        penColor.getRgb(&r_pen, &g_pen, &b_pen, &a_pen);
    }
    else if (figure == 5)
    {
        penColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет дуги", QColorDialog::ShowAlphaChannel);
        penColor.getRgb(&r_pen, &g_pen, &b_pen, &a_pen);
    }
    else if (figure == 6)
    {
        penColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет линии", QColorDialog::ShowAlphaChannel);
        penColor.getRgb(&r_pen, &g_pen, &b_pen, &a_pen);
    }
    else if (figure == 7)
    {
        penColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет обводки", QColorDialog::ShowAlphaChannel);
        penColor.getRgb(&r_pen, &g_pen, &b_pen, &a_pen);
    }
}


void MainWindow::on_pushButton_brushColor_clicked() //нажата кнопка выбора цвета заливки
{
    brushColor = QColorDialog::getColor(Qt::black, this, "Выберите цвет заливки", QColorDialog::ShowAlphaChannel);
    brushColor.getRgb(&r_brush, &g_brush, &b_brush, &a_brush);
}




void MainWindow::on_comboBox_brushStyle_activated(int index) //комбобокс с выбором стиля заливки
{
    if (index == 0)
    {
        ui->pushButton_brushColor->hide();
    }
    else {
        ui->pushButton_brushColor->show();
    }
}

void MainWindow::on_pushButton_clearParam_clicked()
{
    ui->lineEdit_X->clear();
    ui->lineEdit_X_2->clear();
    ui->lineEdit_Y->clear();
    ui->lineEdit_Y_2->clear();
    ui->lineEdit_angle->clear();
    ui->lineEdit_lenghtAngle->clear();
}


void MainWindow::on_lineEdit_X_textChanged()
{
    QPalette pal = ui->lineEdit_X->palette();
    pal.setColor(ui->lineEdit_X->foregroundRole(),Qt::black); //красим лейбл в черный изначально
    int x = ui->lineEdit_X->text().toInt();

    if (x >= mas_x[0] && x <= mas_x[1])
    {
        pal.setColor(ui->lineEdit_X->foregroundRole(), Qt::black);
    }
    else
    {
        pal.setColor(ui->lineEdit_X->foregroundRole(),Qt::red);
    }
    ui->lineEdit_X->setPalette(pal);
}


void MainWindow::on_lineEdit_Y_textChanged()
{
    QPalette pal = ui->lineEdit_Y->palette();
    pal.setColor(ui->lineEdit_Y->foregroundRole(),Qt::black); //красим лейбл в черный изначально
    int y = ui->lineEdit_Y->text().toInt();

    if (y >= mas_y[0] && y <= mas_y[1])
    {
        pal.setColor(ui->lineEdit_Y->foregroundRole(), Qt::black);
    }
    else
    {
        pal.setColor(ui->lineEdit_Y->foregroundRole(),Qt::red);
    }
    ui->lineEdit_Y->setPalette(pal);
}


void MainWindow::on_lineEdit_X_2_textChanged()
{
    QPalette pal = ui->lineEdit_X_2->palette();
    pal.setColor(ui->lineEdit_X_2->foregroundRole(),Qt::black); //красим лейбл в черный изначально
    int x = ui->lineEdit_X_2->text().toInt();

    if (x >= mas_x[0] && x <= mas_x[1])
    {
        pal.setColor(ui->lineEdit_X_2->foregroundRole(), Qt::black);
    }
    else
    {
        pal.setColor(ui->lineEdit_X_2->foregroundRole(),Qt::red);
    }
    ui->lineEdit_X_2->setPalette(pal);
}


void MainWindow::on_lineEdit_Y_2_textChanged()
{
    QPalette pal = ui->lineEdit_Y_2->palette();
    pal.setColor(ui->lineEdit_Y_2->foregroundRole(),Qt::black); //красим лейбл в черный изначально
    int y = ui->lineEdit_Y_2->text().toInt();

    if (y >= mas_y[0] && y <= mas_y[1])
    {
        pal.setColor(ui->lineEdit_Y_2->foregroundRole(), Qt::black);
    }
    else
    {
        pal.setColor(ui->lineEdit_Y_2->foregroundRole(),Qt::red);
    }
    ui->lineEdit_Y_2->setPalette(pal);
}


void MainWindow::on_lineEdit_lenghtAngle_textChanged()
{
    QPalette pal = ui->lineEdit_lenghtAngle->palette();
    pal.setColor(ui->lineEdit_lenghtAngle->foregroundRole(),Qt::black); //красим лейбл в черный изначально
    int lenghtAngle = ui->lineEdit_lenghtAngle->text().toInt();

    if (lenghtAngle > mas_lenghtAngle[0])
    {
        pal.setColor(ui->lineEdit_Y_2->foregroundRole(), Qt::black);
    }
    else
    {
        pal.setColor(ui->lineEdit_Y_2->foregroundRole(),Qt::red);
    }
    ui->lineEdit_lenghtAngle->setPalette(pal);
}

