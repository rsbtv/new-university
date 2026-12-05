#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) //конструктор
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    on_comboBox_figures_currentTextChanged("Пиксель");
    on_comboBox_PenStyle_currentTextChanged("NoPen");
//    on_comboBox_BrushStyle_currentTextChanged("NoBrush");
    ui->comboBox_PenStyle->setCurrentText("NoPen");

    ui->label_PenColor->setText("");
    ui->label_PenColor->hide();
    ui->label_BrushColor->setText("");
    ui->label_BrushColor->hide();
    ui->label_enter->hide();

    this->setWindowTitle("Рисовалка");

}

MainWindow::~MainWindow() //деструктор
{
    delete ui;
}


void MainWindow::on_pushButton_draw_clicked() //запускаем рисование
{
    //считываем введенные значения из lineEdit_X
    bool flag_for_x=true;
    int x=ui->lineEdit_X->text().toInt(&flag_for_x);
    if (!flag_for_x)
    {
        if (ui->comboBox_figures->currentText()=="Пиксель" || ui->comboBox_figures->currentText()=="Прямоугольник")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'X'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Прямая")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'X1'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Эллипс" || ui->comboBox_figures->currentText()=="Окружность"
                 || ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'X центра'");
            return;
        }
    }

    if (x<-32000 || x>32000)
    {
        if (ui->comboBox_figures->currentText()=="Пиксель" || ui->comboBox_figures->currentText()=="Прямоугольник")
        {
            QMessageBox::warning(this,"","Координата 'X' должна быть в пределах от -32000 до 32000");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Прямая")
        {
            QMessageBox::warning(this,"","Координата 'X1' должна быть в пределах от -32000 до 32000");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Эллипс" || ui->comboBox_figures->currentText()=="Окружность"
                 || ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Координата 'X' центра должна быть в пределах от -32000 до 32000");
            return;
        }
    }

    //считываем введенные значения из lineEdit_Y
    bool flag_for_y=true;
    int y=ui->lineEdit_Y->text().toInt(&flag_for_y);
    if (!flag_for_y)
    {
        if (ui->comboBox_figures->currentText()=="Пиксель" || ui->comboBox_figures->currentText()=="Прямоугольник")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Y'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Прямая")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Y1'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Эллипс" || ui->comboBox_figures->currentText()=="Окружность"
                 || ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Y центра'");
            return;
        }
    }

    if (y<-32000 || y>32000)
    {
        if (ui->comboBox_figures->currentText()=="Пиксель" || ui->comboBox_figures->currentText()=="Прямоугольник")
        {
            QMessageBox::warning(this,"","Координата 'Y' должна быть в пределах от -32000 до 32000");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Прямая")
        {
            QMessageBox::warning(this,"","Координата 'Y1' должна быть в пределах от -32000 до 32000");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Эллипс" || ui->comboBox_figures->currentText()=="Окружность"
                 || ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Координата 'Y' центра должна быть в пределах от -32000 до 32000");
            return;
        }
    }

    //считываем введенные значения из lineEdit_W
    bool flag_for_w=true;
    int w=ui->lineEdit_W->text().toInt(&flag_for_w);
    if (!flag_for_w)
    {
        if (ui->comboBox_figures->currentText()=="Прямоугольник")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Ширина'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Прямая")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'X2'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Эллипс" || ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Горизонтальная полуось'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Окружность")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Радиус'");
            return;
        }
    }

    if (w<1 || w>32000)
    {
        if (ui->comboBox_figures->currentText()=="Прямоугольник")
        {
            QMessageBox::warning(this,"","Значение ширины прямоугольника должно быть в пределах от 1 до 32000");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Прямая")
        {
            if (w<-32000 || w>32000)
            {
                QMessageBox::warning(this,"","Координата 'X2' должна быть в пределах от -32000 до 32000");
                return;
            }
        }
        else if (ui->comboBox_figures->currentText()=="Эллипс" || ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Значение горизонтальной полуоси должно быть в пределах от 1 до 32000");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Окружность")
        {
            QMessageBox::warning(this,"","Значение радиуса окружности должно быть в пределах от 1 до 32000");
            return;
        }
    }

    //считываем введенные значения из lineEdit_H
    bool flag_for_h=true;
    int h=ui->lineEdit_H->text().toInt(&flag_for_h);
    if (!flag_for_h)
    {
        if (ui->comboBox_figures->currentText()=="Прямоугольник")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Высота'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Прямая")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Y2'");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Эллипс" || ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Вертикальная полуось'");
            return;
        }
    }

    if (h<1 || h>32000)
    {
        if (ui->comboBox_figures->currentText()=="Прямоугольник")
        {
            QMessageBox::warning(this,"","Значение высоты прямоугольника должно быть в пределах от 1 до 32000");
            return;
        }
        else if (ui->comboBox_figures->currentText()=="Прямая")
        {
            if (h<-32000 || h>32000)
            {
                QMessageBox::warning(this,"","Координата 'Y2' должна быть в пределах от -32000 до 32000");
                return;
            }
        }
        else if (ui->comboBox_figures->currentText()=="Эллипс" || ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Значение вертикальной полуоси должно быть в пределах от 1 до 32000");
            return;
        }
    }

    //считываем введенные значения из lineEdit_angleStart
    bool flag_for_angleStart=true;
    int angleStart=ui->lineEdit_angleStart->text().toInt(&flag_for_angleStart);
    if (!flag_for_angleStart)
    {
        if (ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Начальный угол'");
            return;
        }
    }

    if (angleStart<-360 || angleStart>360)
    {
        QMessageBox::warning(this,"","Значение начального угла должно быть в пределах от -360 до 360 градусов");
        return;
    }

    //считываем введенные значения из lineEdit_angleEnd
    bool flag_for_angleEnd=true;
    int angleEnd=ui->lineEdit_angleEnd->text().toInt(&flag_for_angleEnd);
    if (!flag_for_angleEnd)
    {
        if (ui->comboBox_figures->currentText()=="Дуга")
        {
            QMessageBox::warning(this,"","Ошибка в поле ввода 'Конечный угол'");
            return;
        }
    }

    if (angleEnd<-360 || angleEnd>360)
    {
        QMessageBox::warning(this,"","Значение конечного угла должно быть в пределах от -360 до 360 градусов");
        return;
    }

    //считываем введенные значения из lineEdit_PenWidth
    bool flag_for_penWidth=false;
    int penWidth=ui->lineEdit_PenWidth->text().toInt(&flag_for_penWidth);
    if (ui->comboBox_PenStyle->currentText()!="NoPen")
    {
        if (!flag_for_penWidth)
        {
            if (ui->comboBox_figures->currentText()!="Пиксель")
            {
                QMessageBox::warning(this,"","Ошибка в поле ввода 'Ширина пера'");
                return;
            }
        }

        if (penWidth<1 || penWidth>10)
        {
            if (ui->comboBox_figures->currentText()!="Пиксель")
            {
                QMessageBox::warning(this,"","Значение ширины пера должно быть от 1 до 10");
                return;
            }
        }
    }

    int penStyle=ui->comboBox_PenStyle->currentIndex();
    int brushStyle=ui->comboBox_BrushStyle->currentIndex();

    if (colorPen!=nullptr && colorBrush==nullptr)
    {
        if (ui->comboBox_figures->currentText()=="Пиксель")
        {
            colorBrush=new QColor(*colorPen);
        }
        else
        {
            colorBrush=nullptr;
        }
    }

    if (colorPen==nullptr && colorBrush!=nullptr)
    {
        colorPen=nullptr;
    }

    if (colorPen==nullptr)
    {
        colorPen=new QColor(Qt::black);
    }

    if (colorBrush==nullptr)
    {
        colorBrush=new QColor (Qt::black);
    }

    figure *fig=nullptr;

    QPen pen;
    pen.setWidth(penWidth);
    if (ui->comboBox_PenStyle->currentText()=="NoPen")
    {
        pen.setStyle(Qt::NoPen);
    }
    else
    {
        pen.setStyle(Qt::PenStyle(penStyle));
    }
    pen.setColor(*colorPen);

    QBrush brush;
    if (ui->comboBox_BrushStyle->currentText()=="NoBrush")
    {
        brush.setStyle(Qt::NoBrush);
    }
    else
    {
        brush.setStyle(Qt::BrushStyle(brushStyle));
    }
    brush.setColor(*colorBrush);

    if (ui->comboBox_figures->currentText()=="Пиксель")
    {
        pixel *pix=new pixel;

        pen.setWidth(2);
        pen.setColor(*colorPen);
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            pen.setStyle(Qt::NoPen);
        }
        else
        {
            pen.setStyle(Qt::PenStyle(penStyle));
        }
        pen.setColor(*colorPen);
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            brush.setStyle(Qt::NoBrush);
        }
        else
        {
            brush.setStyle(Qt::SolidPattern);
        }
        brush.setColor(*colorPen);

        pix->setX(x);
        pix->setY(y);

        fig=pix;
    }
    else if (ui->comboBox_figures->currentText()=="Прямая")
    {
        abstractrect *abrect=new line;

        abrect->setX(x);
        abrect->setY(y);
        abrect->setW(w);
        abrect->setH(h);

        fig=abrect;
    }
    else if (ui->comboBox_figures->currentText()=="Прямоугольник")
    {
        abstractrect *abrect=new rectangle;

        abrect->setX(x);
        abrect->setY(y);
        abrect->setW(w);
        abrect->setH(h);

        fig=abrect;
    }
    else if (ui->comboBox_figures->currentText()=="Эллипс")
    {
        abstractrect *abrect=new ellipse;

        abrect->setX(x-w);
        abrect->setY(y-h);
        abrect->setW(w);
        abrect->setH(h);

        fig=abrect;
    }

    else if (ui->comboBox_figures->currentText()=="Окружность")
    {
        circle *circ=new circle;

        circ->setX(x-w);
        circ->setY(y-w);

        circ->setRadius(w);

        fig=circ;
    }

    else if (ui->comboBox_figures->currentText()=="Дуга")
    {
        arch *arc=new arch;

        arc->setX(x-w);
        arc->setY(y-h);
        arc->setW(w);
        arc->setH(h);

        arc->setAngleStart(angleStart);
        arc->setAngleEnd(angleEnd);

        fig=arc;
    }

    else if (ui->comboBox_figures->currentText()=="Многоугольник" || ui->comboBox_figures->currentText()=="Ломаная")
    {
        int pointsCount=pointsDialog.getPointsCount();
        int *mas_x=pointsDialog.getMas_x();
        int *mas_y=pointsDialog.getMas_y();

        if (pointsCount==0 || mas_x==nullptr || mas_y==nullptr)
        {
            QMessageBox::warning(this, "", "Координаты не введены");
            return;
        }

        if (ui->comboBox_figures->currentText()=="Многоугольник")
        {
            abstractpolygon *poly=new polygon;

            poly->setPointsX(mas_x);
            poly->setPointsY(mas_y);
            poly->setPointsCount(pointsCount);

            fig=poly;
        }

        else if (ui->comboBox_figures->currentText()=="Ломаная")
        {
            abstractpolygon *brokenLine=new brokenline;

            brokenLine->setPointsX(mas_x);
            brokenLine->setPointsY(mas_y);
            brokenLine->setPointsCount(pointsCount);

            fig=brokenLine;
        }
    }

    QImage img=QImage(ui->widget->size(), QImage::Format_ARGB32_Premultiplied);
    ui->widget->render(&img);
    QPainter painter(&img);

    painter.setPen(pen);
    painter.setBrush(brush);

    if (fig!=nullptr)
    {
        fig->setPainter(&painter);
        fig->draw();
    }

    ui->widget->setImage(img);
    ui->widget->repaint();
}


void MainWindow::on_pushButton_chosePenColor_clicked() //выбор цвета обводки
{
    QColorDialog dialog;
    dialog.setWindowTitle("Выберите цвет обводки");
    dialog.exec();
    QColor chosedColor=dialog.selectedColor();

    if (colorPen!=nullptr)
    {
        delete colorPen;
    }

    if (!chosedColor.isValid())
    {
        colorPen=nullptr;
        QMessageBox::warning(this,"","Выбран некорректный цвет");
        return;
    }

    colorPen=new QColor(chosedColor);
}


void MainWindow::on_pushButton_choseBrushColor_clicked() //выбор цвета заливки
{
    QColorDialog dialog;
    dialog.setWindowTitle("Выберите цвет заливки");
    dialog.exec();
    QColor chosedColor=dialog.selectedColor();

    if (colorBrush!=nullptr)
    {
        delete colorBrush;
    }

    if (!chosedColor.isValid())
    {
        colorBrush=nullptr;
        QMessageBox::warning(this,"","Выбран некорректный цвет");
        return;
    }

    colorBrush=new QColor(chosedColor);
}


void MainWindow::on_pushButton_entercoordinates_clicked()
{
    pointsDialog.setClosedCheck(true);
    pointsDialog.exec();
}


void MainWindow::on_comboBox_figures_currentTextChanged(const QString &arg1) //настройка интерфейса при выборе определенной фигуры
{
    Q_UNUSED(arg1);

    if (ui->comboBox_figures->currentText()=="Пиксель") //настраиваем интерфейс для рисования пикселя
    {
        //чистим содержимое полей ввода
        ui->lineEdit_X->clear();
        ui->lineEdit_Y->clear();
        ui->lineEdit_W->clear();
        ui->lineEdit_H->clear();
        ui->lineEdit_angleStart->clear();
        ui->lineEdit_angleEnd->clear();
        ui->lineEdit_PenWidth->clear();

        //X
        ui->label_X->setVisible(true);
        ui->lineEdit_X->setVisible(true);

        //Y
        ui->label_Y->setVisible(true);
        ui->lineEdit_Y->setVisible(true);

        //Ширина
        ui->label_W->setVisible(false);
        ui->lineEdit_W->setVisible(false);

        //Высота
        ui->label_H->setVisible(false);
        ui->lineEdit_H->setVisible(false);

        //Начальный угол
        ui->label_angleStart->setVisible(false);
        ui->lineEdit_angleStart->setVisible(false);

        //Конечный угол
        ui->label_angleEnd->setVisible(false);
        ui->lineEdit_angleEnd->setVisible(false);

        //Ширина пера
        ui->label_PenWidth->setVisible(false);
        ui->lineEdit_PenWidth->setVisible(false);

        //Наименования
        ui->label_X->setText("X");
        ui->label_Y->setText("Y");

        //ввод координат
        ui->pushButton_entercoordinates->setVisible(false);

        //comboBox со стилями обводки и заливки
        ui->label_PenStyle->setVisible(true);
        ui->comboBox_PenStyle->setVisible(true);
        ui->label_BrushStyle->setVisible(false);
        ui->comboBox_BrushStyle->setVisible(false);

        //комбобокc для пикселя
        ui->comboBox_PenStyle->removeItem(5);
        ui->comboBox_PenStyle->removeItem(4);
        ui->comboBox_PenStyle->removeItem(3);
        ui->comboBox_PenStyle->removeItem(2);

        //Обводка и заливка
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->pushButton_chosePenColor->setVisible(false);
        }
        else
        {
            ui->pushButton_chosePenColor->setVisible(true);
        }
        ui->pushButton_choseBrushColor->setVisible(false);
//        ui->pushButton_chosePenColor->hide();
//        ui->pushButton_choseBrushColor->show();

        //План Б

    }
    else if (ui->comboBox_figures->currentText()=="Прямая") //настраиваем интерфейс для рисования прямой
    {
        //чистим содержимое полей ввода
        ui->lineEdit_X->clear();
        ui->lineEdit_Y->clear();
        ui->lineEdit_W->clear();
        ui->lineEdit_H->clear();
        ui->lineEdit_angleStart->clear();
        ui->lineEdit_angleEnd->clear();
        ui->lineEdit_PenWidth->clear();

        //X1
        ui->label_X->setVisible(true);
        ui->lineEdit_X->setVisible(true);

        //Y1
        ui->label_Y->setVisible(true);
        ui->lineEdit_Y->setVisible(true);

        //X2
        ui->label_W->setVisible(true);
        ui->lineEdit_W->setVisible(true);

        //Y2
        ui->label_H->setVisible(true);
        ui->lineEdit_H->setVisible(true);

        //Начальный угол
        ui->label_angleStart->setVisible(false);
        ui->lineEdit_angleStart->setVisible(false);

        //Конечный угол
        ui->label_angleEnd->setVisible(false);
        ui->lineEdit_angleEnd->setVisible(false);

        //Ширина пера
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->label_PenWidth->setVisible(false);
            ui->lineEdit_PenWidth->setVisible(false);

        }
        else
        {
            ui->label_PenWidth->setVisible(true);
            ui->lineEdit_PenWidth->setVisible(true);
        }

        //Наименования
        ui->label_X->setText("X1");
        ui->label_Y->setText("Y1");
        ui->label_W->setText("X2");
        ui->label_H->setText("Y2");

        //ввод координат
        ui->pushButton_entercoordinates->setVisible(false);

        //comboBox со стилями обводки и заливки
        ui->comboBox_PenStyle->removeItem(5);
        ui->comboBox_PenStyle->removeItem(4);
        ui->comboBox_PenStyle->removeItem(3);
        ui->comboBox_PenStyle->removeItem(2);
        ui->label_PenStyle->setVisible(true);
        ui->comboBox_PenStyle->setVisible(true);
        ui->label_BrushStyle->setVisible(false);
        ui->comboBox_BrushStyle->setVisible(false);

        //возвращаем комбобокс со стилями после пикселя
        ui->comboBox_PenStyle->addItem("DashLine");
        ui->comboBox_PenStyle->addItem("DotLine");
        ui->comboBox_PenStyle->addItem("DashDotLine");
        ui->comboBox_PenStyle->addItem("DashDotDotLine");

        //Обводка и заливка
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->pushButton_chosePenColor->setVisible(false);
        }
        else
        {
            ui->pushButton_chosePenColor->setVisible(true);
        }
        ui->pushButton_choseBrushColor->setVisible(false);
    }
    else if (ui->comboBox_figures->currentText()=="Прямоугольник") //настраиваем интерфейс для рисования прямоугольника
    {
        //чистим содержимое полей ввода
        ui->lineEdit_X->clear();
        ui->lineEdit_Y->clear();
        ui->lineEdit_W->clear();
        ui->lineEdit_H->clear();
        ui->lineEdit_angleStart->clear();
        ui->lineEdit_angleEnd->clear();
        ui->lineEdit_PenWidth->clear();

        //X
        ui->label_X->setVisible(true);
        ui->lineEdit_X->setVisible(true);

        //Y
        ui->label_Y->setVisible(true);
        ui->lineEdit_Y->setVisible(true);

        //Ширина
        ui->label_W->setVisible(true);
        ui->lineEdit_W->setVisible(true);

        //Высота
        ui->label_H->setVisible(true);
        ui->lineEdit_H->setVisible(true);

        //Начальный угол
        ui->label_angleStart->setVisible(false);
        ui->lineEdit_angleStart->setVisible(false);

        //Конечный угол
        ui->label_angleEnd->setVisible(false);
        ui->lineEdit_angleEnd->setVisible(false);

        //Ширина пера
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->label_PenWidth->setVisible(false);
            ui->lineEdit_PenWidth->setVisible(false);

        }
        else
        {
            ui->label_PenWidth->setVisible(true);
            ui->lineEdit_PenWidth->setVisible(true);
        }

        //Наименования
        ui->label_X->setText("X");
        ui->label_Y->setText("Y");
        ui->label_W->setText("Ширина");
        ui->label_H->setText("Высота");

        //ввод координат
        ui->pushButton_entercoordinates->setVisible(false);

        //comboBox со стилями обводки и заливки
        ui->label_PenStyle->setVisible(true);
        ui->comboBox_PenStyle->setVisible(true);
        ui->label_BrushStyle->setVisible(true);
        ui->comboBox_BrushStyle->setVisible(true);

        //возвращаем комбобокс со стилями после пикселя
        ui->comboBox_PenStyle->removeItem(5);
        ui->comboBox_PenStyle->removeItem(4);
        ui->comboBox_PenStyle->removeItem(3);
        ui->comboBox_PenStyle->removeItem(2);
        ui->comboBox_PenStyle->addItem("DashLine");
        ui->comboBox_PenStyle->addItem("DotLine");
        ui->comboBox_PenStyle->addItem("DashDotLine");
        ui->comboBox_PenStyle->addItem("DashDotDotLine");

        //Обводка и заливка
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->pushButton_chosePenColor->setVisible(false);
        }
        else
        {
            ui->pushButton_chosePenColor->setVisible(true);
        }
        if (ui->comboBox_BrushStyle->currentText()=="NoBrush")
        {
            ui->pushButton_choseBrushColor->setVisible(false);
        }
        else
        {
            ui->pushButton_choseBrushColor->setVisible(true);
        }
    }
    else if (ui->comboBox_figures->currentText()=="Эллипс") //настраиваем интерфейс для рисования эллипса
    {
        //чистим содержимое полей ввода
        ui->lineEdit_X->clear();
        ui->lineEdit_Y->clear();
        ui->lineEdit_W->clear();
        ui->lineEdit_H->clear();
        ui->lineEdit_angleStart->clear();
        ui->lineEdit_angleEnd->clear();
        ui->lineEdit_PenWidth->clear();

        //X центра
        ui->label_X->setVisible(true);
        ui->lineEdit_X->setVisible(true);

        //Y центра
        ui->label_Y->setVisible(true);
        ui->lineEdit_Y->setVisible(true);

        //Горизонтальная полуось
        ui->label_W->setVisible(true);
        ui->lineEdit_W->setVisible(true);

        //Вертикальная полуось
        ui->label_H->setVisible(true);
        ui->lineEdit_H->setVisible(true);

        //Начальный угол
        ui->label_angleStart->setVisible(false);
        ui->lineEdit_angleStart->setVisible(false);

        //Конечный угол
        ui->label_angleEnd->setVisible(false);
        ui->lineEdit_angleEnd->setVisible(false);

        //Ширина пера
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->label_PenWidth->setVisible(false);
            ui->lineEdit_PenWidth->setVisible(false);

        }
        else
        {
            ui->label_PenWidth->setVisible(true);
            ui->lineEdit_PenWidth->setVisible(true);
        }

        //Наименования
        ui->label_X->setText("X центра");
        ui->label_Y->setText("Y центра");
        ui->label_W->setText("Горизонтальная полуось");
        ui->label_H->setText("Вертикальная полуось");

        //ввод координат
        ui->pushButton_entercoordinates->setVisible(false);

        //comboBox со стилями обводки и заливки
        ui->label_PenStyle->setVisible(true);
        ui->comboBox_PenStyle->setVisible(true);
        ui->label_BrushStyle->setVisible(true);
        ui->comboBox_BrushStyle->setVisible(true);

        //возвращаем комбобокс со стилями после пикселя
        ui->comboBox_PenStyle->removeItem(5);
        ui->comboBox_PenStyle->removeItem(4);
        ui->comboBox_PenStyle->removeItem(3);
        ui->comboBox_PenStyle->removeItem(2);
        ui->comboBox_PenStyle->addItem("DashLine");
        ui->comboBox_PenStyle->addItem("DotLine");
        ui->comboBox_PenStyle->addItem("DashDotLine");
        ui->comboBox_PenStyle->addItem("DashDotDotLine");

        //Обводка и заливка
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->pushButton_chosePenColor->setVisible(false);
        }
        else
        {
            ui->pushButton_chosePenColor->setVisible(true);
        }
        if (ui->comboBox_BrushStyle->currentText()=="NoBrush")
        {
            ui->pushButton_choseBrushColor->setVisible(false);
        }
        else
        {
            ui->pushButton_choseBrushColor->setVisible(true);
        }
    }

    else if (ui->comboBox_figures->currentText()=="Окружность") //настраиваем интерфейс для рисования окружности
    {
        //чистим содержимое полей ввода
        ui->lineEdit_X->clear();
        ui->lineEdit_Y->clear();
        ui->lineEdit_W->clear();
        ui->lineEdit_H->clear();
        ui->lineEdit_angleStart->clear();
        ui->lineEdit_angleEnd->clear();
        ui->lineEdit_PenWidth->clear();

        //X центра
        ui->label_X->setVisible(true);
        ui->lineEdit_X->setVisible(true);

        //Y центра
        ui->label_Y->setVisible(true);
        ui->lineEdit_Y->setVisible(true);

        //Радиус
        ui->label_W->setVisible(true);
        ui->lineEdit_W->setVisible(true);

        //H
        ui->label_H->setVisible(false);
        ui->lineEdit_H->setVisible(false);

        //Начальный угол
        ui->label_angleStart->setVisible(false);
        ui->lineEdit_angleStart->setVisible(false);

        //Конечный угол
        ui->label_angleEnd->setVisible(false);
        ui->lineEdit_angleEnd->setVisible(false);

        //Ширина пера
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->label_PenWidth->setVisible(false);
            ui->lineEdit_PenWidth->setVisible(false);

        }
        else
        {
            ui->label_PenWidth->setVisible(true);
            ui->lineEdit_PenWidth->setVisible(true);
        }

        //Наименования
        ui->label_X->setText("X центра");
        ui->label_Y->setText("Y центра");
        ui->label_W->setText("Радиус");

        //ввод координат
        ui->pushButton_entercoordinates->setVisible(false);

        //comboBox со стилями обводки и заливки
        ui->label_PenStyle->setVisible(true);
        ui->comboBox_PenStyle->setVisible(true);
        ui->label_BrushStyle->setVisible(true);
        ui->comboBox_BrushStyle->setVisible(true);

        //возвращаем комбобокс со стилями после пикселя
        ui->comboBox_PenStyle->removeItem(5);
        ui->comboBox_PenStyle->removeItem(4);
        ui->comboBox_PenStyle->removeItem(3);
        ui->comboBox_PenStyle->removeItem(2);
        ui->comboBox_PenStyle->addItem("DashLine");
        ui->comboBox_PenStyle->addItem("DotLine");
        ui->comboBox_PenStyle->addItem("DashDotLine");
        ui->comboBox_PenStyle->addItem("DashDotDotLine");

        //Обводка и заливка
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->pushButton_chosePenColor->setVisible(false);
        }
        else
        {
            ui->pushButton_chosePenColor->setVisible(true);
        }
        if (ui->comboBox_BrushStyle->currentText()=="NoBrush")
        {
            ui->pushButton_choseBrushColor->setVisible(false);
        }
        else
        {
            ui->pushButton_choseBrushColor->setVisible(true);
        }
    }

    else if (ui->comboBox_figures->currentText()=="Дуга") //настраиваем интерфейс для рисования дуги
    {
        //чистим содержимое полей ввода
        ui->lineEdit_X->clear();
        ui->lineEdit_Y->clear();
        ui->lineEdit_W->clear();
        ui->lineEdit_H->clear();
        ui->lineEdit_angleStart->clear();
        ui->lineEdit_angleEnd->clear();
        ui->lineEdit_PenWidth->clear();

        //X центра
        ui->label_X->setVisible(true);
        ui->lineEdit_X->setVisible(true);

        //Y центра
        ui->label_Y->setVisible(true);
        ui->lineEdit_Y->setVisible(true);

        //Горизонтальная полуось
        ui->label_W->setVisible(true);
        ui->lineEdit_W->setVisible(true);

        //Вертикальная полуось
        ui->label_H->setVisible(true);
        ui->lineEdit_H->setVisible(true);

        //Начальный угол
        ui->label_angleStart->setVisible(true);
        ui->lineEdit_angleStart->setVisible(true);

        //Конечный угол
        ui->label_angleEnd->setVisible(true);
        ui->lineEdit_angleEnd->setVisible(true);

        //Ширина пера
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->label_PenWidth->setVisible(false);
            ui->lineEdit_PenWidth->setVisible(false);

        }
        else
        {
            ui->label_PenWidth->setVisible(true);
            ui->lineEdit_PenWidth->setVisible(true);
        }

        //Наименования
        ui->label_X->setText("X центра");
        ui->label_Y->setText("Y центра");
        ui->label_W->setText("Горизонтальная полуось");
        ui->label_H->setText("Вертикальная полуось");

        //ввод координат
        ui->pushButton_entercoordinates->setVisible(false);

        //comboBox со стилями обводки и заливки
        ui->label_PenStyle->setVisible(true);
        ui->comboBox_PenStyle->setVisible(true);
        ui->label_BrushStyle->setVisible(false);
        ui->comboBox_BrushStyle->setVisible(false);

        //возвращаем комбобокс со стилями после пикселя
        ui->comboBox_PenStyle->removeItem(5);
        ui->comboBox_PenStyle->removeItem(4);
        ui->comboBox_PenStyle->removeItem(3);
        ui->comboBox_PenStyle->removeItem(2);
        ui->comboBox_PenStyle->addItem("DashLine");
        ui->comboBox_PenStyle->addItem("DotLine");
        ui->comboBox_PenStyle->addItem("DashDotLine");
        ui->comboBox_PenStyle->addItem("DashDotDotLine");

        //Обводка и заливка
        if (ui->comboBox_PenStyle->currentText()=="NoPen")
        {
            ui->pushButton_chosePenColor->setVisible(false);
        }
        else
        {
            ui->pushButton_chosePenColor->setVisible(true);
        }
        ui->pushButton_choseBrushColor->setVisible(false);
    }

    else if (ui->comboBox_figures->currentText()=="Многоугольник" || ui->comboBox_figures->currentText()=="Ломаная")
    {
        //чистим содержимое полей ввода
        ui->lineEdit_X->clear();
        ui->lineEdit_Y->clear();
        ui->lineEdit_W->clear();
        ui->lineEdit_H->clear();
        ui->lineEdit_angleStart->clear();
        ui->lineEdit_angleEnd->clear();
        ui->lineEdit_PenWidth->clear();

        if (ui->comboBox_figures->currentText()=="Многоугольник") //настраиваем интерфейс для рисования многоугольника
        {
            //X
            ui->label_X->setVisible(false);
            ui->lineEdit_X->setVisible(false);

            //Y
            ui->label_Y->setVisible(false);
            ui->lineEdit_Y->setVisible(false);

            //Ширина
            ui->label_W->setVisible(false);
            ui->lineEdit_W->setVisible(false);

            //Высота
            ui->label_H->setVisible(false);
            ui->lineEdit_H->setVisible(false);

            //Начальный угол
            ui->label_angleStart->setVisible(false);
            ui->lineEdit_angleStart->setVisible(false);

            //Конечный угол
            ui->label_angleEnd->setVisible(false);
            ui->lineEdit_angleEnd->setVisible(false);

            //Ширина пера
            if (ui->comboBox_PenStyle->currentText()=="NoPen")
            {
                ui->label_PenWidth->setVisible(false);
                ui->lineEdit_PenWidth->setVisible(false);

            }
            else
            {
                ui->label_PenWidth->setVisible(true);
                ui->lineEdit_PenWidth->setVisible(true);
            }

            //ввод координат
            ui->pushButton_entercoordinates->setVisible(true);

            //comboBox со стилями обводки и заливки
            ui->label_PenStyle->setVisible(true);
            ui->comboBox_PenStyle->setVisible(true);
            ui->label_BrushStyle->setVisible(true);
            ui->comboBox_BrushStyle->setVisible(true);

            //возвращаем комбобокс со стилями после пикселя
            ui->comboBox_PenStyle->removeItem(5);
            ui->comboBox_PenStyle->removeItem(4);
            ui->comboBox_PenStyle->removeItem(3);
            ui->comboBox_PenStyle->removeItem(2);
            ui->comboBox_PenStyle->addItem("DashLine");
            ui->comboBox_PenStyle->addItem("DotLine");
            ui->comboBox_PenStyle->addItem("DashDotLine");
            ui->comboBox_PenStyle->addItem("DashDotDotLine");

            //Обводка и заливка
            if (ui->comboBox_PenStyle->currentText()=="NoPen")
            {
                ui->pushButton_chosePenColor->setVisible(false);
            }
            else
            {
                ui->pushButton_chosePenColor->setVisible(true);
            }
            if (ui->comboBox_BrushStyle->currentText()=="NoBrush")
            {
                ui->pushButton_choseBrushColor->setVisible(false);
            }
            else
            {
                ui->pushButton_choseBrushColor->setVisible(true);
            }
        }

        else if (ui->comboBox_figures->currentText()=="Ломаная") //настраиваем интерфейс для рисования ломаной
        {
            //X
            ui->label_X->setVisible(false);
            ui->lineEdit_X->setVisible(false);

            //Y
            ui->label_Y->setVisible(false);
            ui->lineEdit_Y->setVisible(false);

            //Ширина
            ui->label_W->setVisible(false);
            ui->lineEdit_W->setVisible(false);

            //Высота
            ui->label_H->setVisible(false);
            ui->lineEdit_H->setVisible(false);

            //Начальный угол
            ui->label_angleStart->setVisible(false);
            ui->lineEdit_angleStart->setVisible(false);

            //Конечный угол
            ui->label_angleEnd->setVisible(false);
            ui->lineEdit_angleEnd->setVisible(false);

            //Ширина пера
            if (ui->comboBox_PenStyle->currentText()=="NoPen")
            {
                ui->label_PenWidth->setVisible(false);
                ui->lineEdit_PenWidth->setVisible(false);

            }
            else
            {
                ui->label_PenWidth->setVisible(true);
                ui->lineEdit_PenWidth->setVisible(true);
            }

            //ввод координат
            ui->pushButton_entercoordinates->setVisible(true);

            //comboBox со стилями обводки и заливки
            ui->label_PenStyle->setVisible(true);
            ui->comboBox_PenStyle->setVisible(true);
            ui->label_BrushStyle->setVisible(false);
            ui->comboBox_BrushStyle->setVisible(false);

            //возвращаем комбобокс со стилями после пикселя
            ui->comboBox_PenStyle->removeItem(5);
            ui->comboBox_PenStyle->removeItem(4);
            ui->comboBox_PenStyle->removeItem(3);
            ui->comboBox_PenStyle->removeItem(2);
            ui->comboBox_PenStyle->addItem("DashLine");
            ui->comboBox_PenStyle->addItem("DotLine");
            ui->comboBox_PenStyle->addItem("DashDotLine");
            ui->comboBox_PenStyle->addItem("DashDotDotLine");

            //Обводка и заливка
            if (ui->comboBox_PenStyle->currentText()=="NoPen")
            {
                ui->pushButton_chosePenColor->setVisible(false);
            }
            else
            {
                ui->pushButton_chosePenColor->setVisible(true);
            }
            ui->pushButton_choseBrushColor->setVisible(false);
        }
    }
}


void MainWindow::on_pushButton_clear_clicked() //функция очистки виджета
{
    ui->widget->img.fill(0);
    repaint();
}

void MainWindow::on_comboBox_PenStyle_currentTextChanged(const QString &arg1) //настраиваем интерфейс при стиле обводки NoPen
{
    Q_UNUSED(arg1);

    if (ui->comboBox_PenStyle->currentText()=="NoPen") //настраиваем интерфейс для рисования пикселя
    {
        ui->label_PenWidth->setVisible(false);
        ui->lineEdit_PenWidth->setVisible(false);
        ui->pushButton_chosePenColor->setVisible(false);
    }
    else
    {
        if (ui->comboBox_figures->currentText()=="Пиксель")
        {
            ui->label_PenWidth->setVisible(false);
            ui->lineEdit_PenWidth->setVisible(false);
            ui->pushButton_chosePenColor->setVisible(true);
        }
        else
        {
            ui->label_PenWidth->setVisible(true);
            ui->lineEdit_PenWidth->setVisible(true);
            ui->pushButton_chosePenColor->setVisible(true);
        }
    }
}

void MainWindow::on_comboBox_BrushStyle_currentTextChanged(const QString &arg1) //настраиваем интерфейс при стиле заливке NoBrush
{
    Q_UNUSED(arg1);

    if (ui->comboBox_BrushStyle->currentText()=="NoBrush") //настраиваем интерфейс для рисования пикселя
    {
        ui->pushButton_choseBrushColor->setVisible(false);
    }
    else
    {
        ui->pushButton_choseBrushColor->setVisible(true);
    }
}
