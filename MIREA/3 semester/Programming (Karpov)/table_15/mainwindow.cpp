#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(KOL_COL);
    ui->tableWidget->setRowCount(0);
    for (int i=0;i<KOL_COL;i++)
    {
        ui->tableWidget->setColumnWidth(i,180);
    }
    obj_data=nullptr;
    ui->widget->create_im(ui->widget->width(),ui->widget->height());



}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_spinBox_valueChanged(int arg1)//при смене значения  в спинбоксе
{   int rows=arg1*2;//на каждый граф элемент по 2 строки


    int CurrentRows=ui->tableWidget->rowCount();//на графический элемент по 2 строки
    int old_val=CurrentRows/2;
    if (CurrentRows<0)
    {
        CurrentRows=0;
    }
    if (rows>CurrentRows)//добавляем строки

    {


        ui->tableWidget->setRowCount(rows);
        int i=CurrentRows;
        QTableWidgetItem *ti;
        QComboBox * cb;
        while (i<rows)
        {

            ti=new QTableWidgetItem;
            ti->setText("Объект");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(i,0);//удаляем старый виджет
            ui->tableWidget->setItem(i,0,ti);

            ti=new QTableWidgetItem;
            ti->setText("X");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(i,0);//удаляем старый виджет
            ui->tableWidget->setItem(i,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(i,0);//удаляем старый виджет
            ui->tableWidget->setItem(i,2,ti);

            ti=new QTableWidgetItem;
            ti->setText("Цвет точки");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(i,0);//удаляем старый виджет
            ui->tableWidget->setItem(i,3,ti);

            for (int j=4;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->setItem(i,j,ti);
            }
            i++;
            cb=new QComboBox;
            cb->addItem("Точка");
            cb->addItem("Линия");
            cb->addItem("Прямоугольник");
            cb->addItem("Окружность");
            cb->addItem("Эллипс");
            cb->addItem("Дуга");
            cb->addItem("Ломаная");
            cb->addItem("Многоугольник");
            cb->setProperty("row",i);
            connect(cb,SIGNAL(activated(int)),this,SLOT(cb_click(int)));
            connect(cb,SIGNAL(currentIndexChanged(int)),this,SLOT(cb_click(int)));
            ui->tableWidget->setCellWidget(i,0,cb);


            ti=new QTableWidgetItem;
            ti->setText("0");

            ui->tableWidget->setItem(i,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");

            ui->tableWidget->setItem(i,2,ti);

            QPushButton *pb=new QPushButton(this);
            pb->setText("Задать цвет");
            pb->setProperty("row",i);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->setCellWidget(i,3,pb);

            for (int j=4;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->setItem(i,j,ti);
            }
            i++;

        }
    }
    else//удаляем строки
    {ui->tableWidget->setRowCount(rows);

    }
    if (arg1<=0)
    {   delete [] obj_data;
        obj_data=nullptr;

    }
    else {
        if((old_val==0)||(obj_data==nullptr))
            obj_data=new T_OBJ_DATA[arg1];
        else {
            if(old_val<arg1)
            {//добавляем
                T_OBJ_DATA*n_obj_data=obj_data;
                obj_data=new T_OBJ_DATA[arg1];
                memcpy(obj_data,n_obj_data,old_val*sizeof(T_OBJ_DATA));
                //выше копировали старые данные
                delete [] n_obj_data;
                //инициализация значений
                for (int i=old_val;i<arg1;i++)
                {
                    obj_data[i].kol=0;
                    obj_data[i].mas=nullptr;
                    obj_data[i].kol1=0;
                    obj_data[i].mas1=nullptr;
                    obj_data[i].my_pen.SetCol(0,0,0,0);
                    obj_data[i].my_pen.SetStyle(1);
                    obj_data[i].my_pen.SetWidth(0);
                    obj_data[i].my_brush.SetCol(0,0,0,255);
                    obj_data[i].my_brush.SetStyle(2);

                }
            }
            else {
                //удаляем
                T_OBJ_DATA*n_obj_data=obj_data;
                obj_data=new T_OBJ_DATA[arg1];
                memcpy(obj_data,n_obj_data,arg1*sizeof(T_OBJ_DATA));
                //выше копировали старые данные
                for (int i=arg1; i<old_val;i++)
                {   //освобождение памяти внутри ненужных структур
                    if (n_obj_data[i].kol>0)
                        delete [] n_obj_data[i].mas;
                    if (n_obj_data[i].kol1>0)
                        delete [] n_obj_data[i].mas1;


                }
                delete [] n_obj_data;
            }
        }
    }


}
void MainWindow::cb_click(int arg1)//при смене индекса в комбобоксе
{
    int row=0;
    QComboBox *cb=qobject_cast<QComboBox*>(sender());;
    if(cb!=nullptr)
    {row=cb->property("row").toInt();
        QTableWidgetItem *ti;

        int index=(row-1)/2;

        obj_data[index].kol=0;
        obj_data[index].mas=nullptr;
        obj_data[index].kol1=0;
        obj_data[index].mas1=nullptr;
        obj_data[index].my_pen.SetCol(0,0,0,255);
        obj_data[index].my_pen.SetStyle(1);
        obj_data[index].my_brush.SetCol(0,0,0,255);
        obj_data[index].my_brush.SetStyle(0);

        switch(arg1)
        {case 0://точка

        {

            int rowm=row-1;
            ifLine=false;
            isPixel=true;
            isRect=false;
            isSphere=false;
            isEllipse=false;
            isArc=false;
            isPolyline=false;
            isPolygon=false;

            //строка значений


            ti=new QTableWidgetItem;
            ti->setText("X");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,1);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,2);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет точки");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,3);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,3,ti);
            for (int j=4;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(rowm,j,ti);
            }
            //cтрока значений




            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,1);//удаляем старый виджет
            ui->tableWidget->setItem(row,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,2);//удаляем старый виджет
            ui->tableWidget->setItem(row,2,ti);

            QPushButton *pb=new QPushButton(this);
            ti=new QTableWidgetItem;


            ui->tableWidget->setItem(row,3,ti);
            pb->setText("Задать цвет");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->removeCellWidget(row,3);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,3,pb);

            for (int j=4;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(row,j,ti);
            }
            break;

        }
        case 1://линия
        {   ifLine=true;
            isPixel=false;
            isRect=false;
            isSphere=false;
            isEllipse=false;
            isArc=false;
            isPolyline=false;
            isPolygon=false;
            int rowm=row-1;
            QTableWidgetItem *ti;
            //строка подписей

            ti=new QTableWidgetItem;
            ti->setText("X1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,1);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,2);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("X2");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,3);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,3,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y2");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,4);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,4,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет линии");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,5);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,5,ti);

            for (int j=6;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(rowm,j,ti);
            }
            //cтрока значений

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,1);//удаляем старый виджет
            ui->tableWidget->setItem(row,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,2);//удаляем старый виджет
            ui->tableWidget->setItem(row,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,3);//удаляем старый виджет
            ui->tableWidget->setItem(row,3,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,4);//удаляем старый виджет
            ui->tableWidget->setItem(row,4,ti);
            QPushButton *pb=new QPushButton(this);
            pb->setText("Задать цвет");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->removeCellWidget(row,5);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,5,pb);
            for (int j=6;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(row,j,ti);
            }
            break;
        }
        case 2://прямоугольник
        {   ifLine=false;
            isPixel=false;
            isRect=true;
            isSphere=false;
            isEllipse=false;
            isArc=false;
            isPolyline=false;
            isPolygon=false;
            int rowm=row-1;

            QTableWidgetItem *ti;
            //строка подписей

            ti=new QTableWidgetItem;
            ti->setText("X1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,1);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,2);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("X2");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,3);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,3,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y2");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,4);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,4,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет линии");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,5);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,5,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет заливки");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,6);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,6,ti);
            for (int j=7;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(rowm,j,ti);
            }
            //cтрока значений

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,1);//удаляем старый виджет
            ui->tableWidget->setItem(row,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,2);//удаляем старый виджет
            ui->tableWidget->setItem(row,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,3);//удаляем старый виджет
            ui->tableWidget->setItem(row,3,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,4);//удаляем старый виджет
            ui->tableWidget->setItem(row,4,ti);
            QPushButton *pb=new QPushButton(this);
            pb->setText("Задать цвет линии");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->removeCellWidget(row,5);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,5,pb);
            pb=new QPushButton(this);
            pb->setText("Задать цвет заливки");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(br_click()));
            ui->tableWidget->removeCellWidget(row,6);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,6,pb);
            for (int j=7;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(row,j,ti);
            }
            break;
        }
        case 3://окружность
        {int rowm=row-1;
            ifLine=false;
            isPixel=false;
            isRect=false;
            isSphere=true;
            isEllipse=false;
            isArc=false;
            isPolyline=false;
            isPolygon=false;

            QTableWidgetItem *ti;
            //строка подписей

            ti=new QTableWidgetItem;
            ti->setText("X1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,1);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,2);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("R");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,3);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,3,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет линии");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,4);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,4,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет заливки");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,5);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,5,ti);
            for (int j=6;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(rowm,j,ti);
            }
            //cтрока значений

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,1);//удаляем старый виджет
            ui->tableWidget->setItem(row,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,2);//удаляем старый виджет
            ui->tableWidget->setItem(row,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,3);//удаляем старый виджет
            ui->tableWidget->setItem(row,3,ti);
            QPushButton *pb=new QPushButton(this);
            pb->setText("Задать цвет линии");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->removeCellWidget(row,4);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,4,pb);
            pb=new QPushButton(this);
            pb->setText("Задать цвет заливки");
            pb->setProperty("row",row);

            connect(pb,SIGNAL(clicked()),this,SLOT(br_click()));
            ui->tableWidget->removeCellWidget(row,5);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,5,pb);
            for (int j=6;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(row,j,ti);
            }
            break;

        }
        case 4://эллипс
        {   ifLine=false;
            isPixel=false;
            isRect=false;
            isSphere=false;
            isEllipse=true;
            isArc=false;
            isPolyline=false;
            isPolygon=false;
            int rowm=row-1;

            QTableWidgetItem *ti;
            //строка подписей

            ti=new QTableWidgetItem;
            ti->setText("X1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,1);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,2);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("R1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,3);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,3,ti);

            ti=new QTableWidgetItem;
            ti->setText("R2");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,4);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,4,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет линии");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,5);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,5,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет заливки");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,6);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,6,ti);
            for (int j=7;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(rowm,j,ti);
            }
            //cтрока значений

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,1);//удаляем старый виджет
            ui->tableWidget->setItem(row,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,2);//удаляем старый виджет
            ui->tableWidget->setItem(row,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,3);//удаляем старый виджет
            ui->tableWidget->setItem(row,3,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,4);//удаляем старый виджет
            ui->tableWidget->setItem(row,4,ti);
            QPushButton *pb=new QPushButton(this);
            pb->setText("Задать цвет линии");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->removeCellWidget(row,5);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,5,pb);
            pb=new QPushButton(this);
            pb->setText("Задать цвет заливки");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(br_click()));
            ui->tableWidget->removeCellWidget(row,6);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,6,pb);
            for (int j=7;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(row,j,ti);
            }
            break;
        }
        case 5://дуга
        {   ifLine=false;
            isPixel=false;
            isRect=false;
            isSphere=false;
            isEllipse=false;
            isArc=true;
            isPolyline=false;
            isPolygon=false;

            int rowm=row-1;

            QTableWidgetItem *ti;
            //строка подписей

            ti=new QTableWidgetItem;
            ti->setText("X1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,1);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Y1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,2);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("R1");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,3);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,3,ti);

            ti=new QTableWidgetItem;
            ti->setText("R2");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,4);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,4,ti);
            ti=new QTableWidgetItem;
            ti->setText("Начальный угол°");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,5);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,5,ti);
            ti=new QTableWidgetItem;
            ti->setText("Угловая длина°");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,6);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,6,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет линии");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,7);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,7,ti);

            for (int j=8;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(rowm,j,ti);
            }
            //cтрока значений

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,1);//удаляем старый виджет
            ui->tableWidget->setItem(row,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,2);//удаляем старый виджет
            ui->tableWidget->setItem(row,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,3);//удаляем старый виджет
            ui->tableWidget->setItem(row,3,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,4);//удаляем старый виджет
            ui->tableWidget->setItem(row,4,ti);
            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,5);//удаляем старый виджет
            ui->tableWidget->setItem(row,5,ti);

            ti=new QTableWidgetItem;
            ti->setText("0");
            ui->tableWidget->removeCellWidget(row,6);//удаляем старый виджет
            ui->tableWidget->setItem(row,6,ti);

            QPushButton *pb=new QPushButton(this);
            pb->setText("Задать цвет линии");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->removeCellWidget(row,7);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,7,pb);

            for (int j=8;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(row,j,ti);
            }
            break;
        }
        case 6://ломаная
        {   ifLine=false;
            isPixel=false;
            isRect=false;
            isSphere=false;
            isEllipse=false;
            isArc=false;
            isPolyline=true;
            isPolygon=false;
            int rowm=row-1;

            //строка значений


            ti=new QTableWidgetItem;
            ti->setText("Цвет и стиль линии");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,1);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Координаты");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,2);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,2,ti);
            for (int j=3;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(rowm,j,ti);
            }
            //cтрока значений




            QPushButton *pb=new QPushButton(this);
            pb->setText("Задать цвет");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->removeCellWidget(row,1);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,1,pb);
            pb=new QPushButton(this);
            pb->setText("Координаты");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(lt_click()));
            ui->tableWidget->removeCellWidget(row,2);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,2,pb);

            for (int j=3;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(row,j,ti);
            }
            break;
        }
        case 7://многоугольник
        {   ifLine=false;
            isPixel=false;
            isRect=false;
            isSphere=false;
            isEllipse=false;
            isArc=false;
            isPolyline=false;
            isPolygon=true;
            int rowm=row-1;

            //строка значений


            ti=new QTableWidgetItem;
            ti->setText("Цвет и стиль линии");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,1);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,1,ti);

            ti=new QTableWidgetItem;
            ti->setText("Координаты");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,2);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,2,ti);
            ti=new QTableWidgetItem;
            ti->setText("Цвет и стиль заливки");
            ti->setFlags(ti->flags()&0xfffffffd);
            ui->tableWidget->removeCellWidget(rowm,3);//удаляем старый виджет
            ui->tableWidget->setItem(rowm,3,ti);
            for (int j=4;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(rowm,j,ti);
            }
            //cтрока значений

            QPushButton *pb=new QPushButton(this);
            pb->setText("Задать");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(pb_click()));
            ui->tableWidget->removeCellWidget(row,1);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,1,pb);
            pb=new QPushButton(this);
            pb->setText("Координаты");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(lt_click()));
            ui->tableWidget->removeCellWidget(row,2);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,2,pb);
            pb=new QPushButton(this);
            pb->setText("Задать");
            pb->setProperty("row",row);
            connect(pb,SIGNAL(clicked()),this,SLOT(br_click()));
            ui->tableWidget->removeCellWidget(row,3);//удаляем старый виджет
            ui->tableWidget->setCellWidget(row,3,pb);

            for (int j=4;j<KOL_COL;j++)
            {
                ti=new QTableWidgetItem;
                ti->setText("---");
                ti->setFlags(ti->flags()&0xffffffdd);
                ui->tableWidget->removeCellWidget(row,j);//удаляем старый виджет
                ui->tableWidget->setItem(row,j,ti);
            }
            break;
        }

        }
    }

}

void MainWindow::pb_click()//кнопка вызова окна выбора стиля ручки
{   QPushButton *pb=qobject_cast<QPushButton*>(sender());
    int row=pb->property("row").toInt();
    Dialog dial;
    QComboBox *cb=qobject_cast<QComboBox*>(ui->tableWidget->cellWidget(row,0));

    int index=(row-1)/2;
    dial.setStyleVisible(cb->currentIndex()>0);
    dial.setWidthVisible(cb->currentIndex()>0);



    //получить предыдущие значения стиля
    pen pen;
    int a=0,r=0,g=0,b=0,s = 0,w=0;
    obj_data[index].my_pen.GetCol(r,g,b,a);
    s=obj_data[index].my_pen.GetStyle();

    w=obj_data[index].my_pen.GetWidth();
    pen.SetCol(r,g,b,a);
    pen.SetStyle(s);
    pen.SetWidth(w);

    dial.setValue(pen);
    dial.exec();

    dial.GetCol(r,g,b,a);
    s=dial.GetStyle();

    w=dial.GetWidth();

    obj_data[index].my_pen.SetCol(r,g,b,a);
    obj_data[index].my_pen.SetStyle(s);
    obj_data[index].my_pen.SetWidth(w);


    //сохранить значения из диал

    //dial->GetCol()


}

void MainWindow::br_click()//при нажатии на кнопку выбора стиля заливки
{
    QPushButton *pb=qobject_cast<QPushButton*>(sender());
    int row=pb->property("row").toInt();
    int index=(row-1)/2;
    int a=0,r=0,g=0,b=0,s = 2;
    Dialog_brush dial_br;


    //получить предыдущие значения стиля
    brush_style brush;


    obj_data[index].my_brush.GetCol(r,g,b,a);
    s=obj_data[index].my_brush.GetStyle();


    brush.SetCol(r,g,b,a);
    brush.SetStyle(s);



    dial_br.setValue(brush);
    dial_br.exec();

    s=dial_br.getValueStyle();
    r=dial_br.getValueRed();
    g=dial_br.getValueGreen();
    b=dial_br.getValueBlue();
    a=dial_br.getValueAlpha();




    obj_data[index].my_brush.SetCol(r,g,b,a);
    obj_data[index].my_brush.SetStyle(s);


}

void MainWindow::lt_click()//кнопка задания координат
{   QPushButton *pb=qobject_cast<QPushButton*>(sender());
    int row=pb->property("row").toInt();
    int index=(row-1)/2;


    QComboBox *cb=qobject_cast<QComboBox*>(ui->tableWidget->cellWidget(row,0));
    QComboBox *cb1=qobject_cast<QComboBox*>(ui->tableWidget->cellWidget(3,0));


    points_table dial_lt;
    points_table dial_lt1;
    //получить предыдущие значения стиля

    if ((cb->currentIndex()==6)||(cb1->currentIndex()==6))
    {
        dial_lt.SetValue(obj_data[index].kol,obj_data[index].mas);

        //    dial.setValue(pen);


        dial_lt.exec();
        //сохранить значения из dial

        dial_lt.GetValue(obj_data[index].kol,obj_data[index].mas);
    }
    else if ((cb->currentIndex()==7)||(cb1->currentIndex()==7))
    {
        dial_lt1.SetValue(obj_data[index].kol1,obj_data[index].mas1);

        //    dial.setValue(pen);


        dial_lt1.exec();
        //сохранить значения из dial

        dial_lt1.GetValue(obj_data[index].kol1,obj_data[index].mas1);

    }



}

void MainWindow::on_DrawButton_clicked()
{

    QComboBox *cb;
    int val = 0;
    int x=0,y = 0,x1=0,y1=0,rad=0,rad2=0,angle,anglelen,s = 0,w;
    bool flag;

    int fl_warning=0;
    int indx = 0;



    int size_tabl=ui->spinBox->value()*2;

    for (int i=1; i<size_tabl;i=i+2)
    {   indx=(i-1)/2;
        cb = qobject_cast<QComboBox *>(ui->tableWidget->cellWidget(i,0));
        val=cb->currentIndex();
        switch (val)
        {
        case 0: //точка
        {
            pixel my_pixel;

            x=ui->tableWidget->item(i,1)->text().toInt(&flag);
            if (!flag||x<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Внимание:", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;

                }

            }

            y=ui->tableWidget->item(i,2)->text().toInt(&flag);
            if (!flag ||y<0)
            { if (fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;

                }
            }

            if  (flag && my_pixel.SetXY(x,y) )
            {
                int a,r,g,b;
                obj_data[indx].my_pen.GetCol(r,g,b,a);
                w=obj_data[indx].my_pen.GetWidth();
                my_pixel.SetCol(r,g,b,a);
                my_pixel.SetXY(x,y);
                my_pixel.wns.SetWidth(w);

                my_pixel.draw(ui->widget->im);
                repaint();

            }

            break;
        }
        case 1: //линия
        {
            line line;
            x=ui->tableWidget->item(i,1)->text().toInt(&flag);
            if (!flag||x<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                }

            }

            y=ui->tableWidget->item(i,2)->text().toInt(&flag);
            if (!flag||y<0)
            { if (fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                }
            }
            x1=ui->tableWidget->item(i,3)->text().toInt(&flag);
            if (!flag||x1<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                }

            }

            y1=ui->tableWidget->item(i,4)->text().toInt(&flag);
            if (!flag||y1<0)
            { if (fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                }
            }

            if  ((flag && line.point1.SetXY(x,y) && line.point2.SetXY(x1,y1)))
            {
                int a,r,g,b,w,s;
                obj_data[indx].my_pen.GetCol(r,g,b,a);
                w=obj_data[indx].my_pen.GetWidth();
                s=obj_data[indx].my_pen.GetStyle();
                line.wns.SetCol(r,g,b,a);
                line.wns.SetStyle(s);
                line.wns.SetWidth(w);
                line.point1.SetXY(x,y);
                line.point2.SetXY(x1,y1);
                line.draw(ui->widget->im);
                repaint();

            }

            break;
        }
        case 2://прямоугольник
        {

            class rect m_rect;
            x=ui->tableWidget->item(i,1)->text().toInt(&flag);
            if (!flag||x<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                }

            }

            y=ui->tableWidget->item(i,2)->text().toInt(&flag);
            if (!flag||y<0)
            { if (fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }
            }
            x1=ui->tableWidget->item(i,3)->text().toInt(&flag);
            if (!flag||x1<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }

            }

            y1=ui->tableWidget->item(i,4)->text().toInt(&flag);
            if (!flag||y1<0)
            { if (fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }
            }
            if(flag)
            {
                int a,r,g,b,w,s,s_b,r1,g1,b1,a1;
                obj_data[indx].my_pen.GetCol(r,g,b,a);
                obj_data[indx].my_brush.GetCol(r1,g1,b1,a1);
                w=obj_data[indx].my_pen.GetWidth();
                s=obj_data[indx].my_pen.GetStyle();
                s_b=obj_data[indx].my_brush.GetStyle();
                m_rect.ws_pen.SetCol(r,g,b,a);
                m_rect.ws_brush.SetStyle(s_b);
                m_rect.ws_pen.SetStyle(s);
                m_rect.ws_pen.SetWidth(w);

                m_rect.ws_brush.SetCol(r1,g1,b1,a1);

                m_rect.tl_point.SetXY(x,y);
                m_rect.br_point.SetXY(x1,y1);
                m_rect.draw(ui->widget->im);
                repaint();

            }
            break;
        }
        case 3://круг
        {

            circle m_circle;
            x=ui->tableWidget->item(i,1)->text().toInt(&flag);
            if (!flag||x<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                }

            }

            y=ui->tableWidget->item(i,2)->text().toInt(&flag);
            if (!flag||y<0)
            { if (fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }
            }
            rad=ui->tableWidget->item(i,3)->text().toInt(&flag);
            if (!flag||rad<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }

            }


            if(flag)
            {
                int a,r,g,b,w,s,s_b,r1,g1,b1,a1;
                obj_data[indx].my_pen.GetCol(r,g,b,a);
                obj_data[indx].my_brush.GetCol(r1,g1,b1,a1);
                w=obj_data[indx].my_pen.GetWidth();
                s=obj_data[indx].my_pen.GetStyle();
                s_b=obj_data[indx].my_brush.GetStyle();
                m_circle.ws_pen.SetCol(r,g,b,a);
                m_circle.ws_brush.SetStyle(s_b);
                m_circle.ws_pen.SetStyle(s);
                m_circle.ws_pen.SetWidth(w);

                m_circle.ws_brush.SetCol(r1,g1,b1,a1);

                m_circle.start.SetXY(x,y);
                m_circle.SetRad(rad);

                m_circle.draw(ui->widget->im);
                repaint();

            }
            break;
        }
        case 4://эллипс
        {

            ellipse m_el;
            x=ui->tableWidget->item(i,1)->text().toInt(&flag);
            if (!flag||x<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                }

            }

            y=ui->tableWidget->item(i,2)->text().toInt(&flag);
            if (!flag||y<0)
            { if (fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }
            }
            rad=ui->tableWidget->item(i,3)->text().toInt(&flag);
            if (!flag||rad<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }

            }
            rad2=ui->tableWidget->item(i,4)->text().toInt(&flag);
            if (!flag||rad2<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }

            }


            if(flag)
            {
                int a,r,g,b,w,s,s_b,r1,g1,b1,a1;
                obj_data[indx].my_pen.GetCol(r,g,b,a);
                obj_data[indx].my_brush.GetCol(r1,g1,b1,a1);
                w=obj_data[indx].my_pen.GetWidth();
                s=obj_data[indx].my_pen.GetStyle();
                s_b=obj_data[indx].my_brush.GetStyle();
                m_el.ws_pen.SetCol(r,g,b,a);
                m_el.ws_brush.SetStyle(s_b);
                m_el.ws_pen.SetStyle(s);
                m_el.ws_pen.SetWidth(w);

                m_el.ws_brush.SetCol(r1,g1,b1,a1);

                m_el.start.SetXY(x,y);
                m_el.SetRad(rad,rad2);

                m_el.draw(ui->widget->im);
                repaint();
                repaint();

            }
            break;
        }
        case 5://дуга
        {

            arc my_arc;
            x=ui->tableWidget->item(i,1)->text().toInt(&flag);
            if (!flag||x<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                }

            }

            y=ui->tableWidget->item(i,2)->text().toInt(&flag);
            if (!flag||y<0)
            { if (fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }
            }
            rad=ui->tableWidget->item(i,3)->text().toInt(&flag);
            if (!flag||rad<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }

            }
            rad2=ui->tableWidget->item(i,4)->text().toInt(&flag);
            if (!flag||rad2<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }

            }
            angle=ui->tableWidget->item(i,5)->text().toInt(&flag);
            if (!flag||angle<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }

            }
            anglelen=ui->tableWidget->item(i,6)->text().toInt(&flag);
            if (!flag||anglelen<0)
            {   if(fl_warning<1)
                {
                    QMessageBox::warning(this, "Ошибка", "Некоторые из ячеек пусты или содержат некоректные значения");
                    fl_warning+=1;
                    s++;
                }

            }


            if(flag)
            {
                int a,r,g,b,w,s;
                obj_data[indx].my_pen.GetCol(r,g,b,a);

                w=obj_data[indx].my_pen.GetWidth();
                s=obj_data[indx].my_pen.GetStyle();

                my_arc.ws_pen.SetCol(r,g,b,a);

                my_arc.ws_pen.SetStyle(s);
                my_arc.ws_pen.SetWidth(w);



                my_arc.start.SetXY(x,y);
                my_arc.rad_el.SetRad(rad,rad2);
                my_arc.SetAngles(angle,anglelen);
                my_arc.draw(ui->widget->im);
                repaint();

            }
            break;

        }
        case 6://ломаная
        {   points_table p_t;
            polyline pl;
            int w;


            int a,r,g,b,s;
            QColor color;
            obj_data[indx].my_pen.GetCol(r,g,b,a);
            w=obj_data[indx].my_pen.GetWidth();
            s=obj_data[indx].my_pen.GetStyle();

            pl.ws_pen.SetCol(r,g,b,a);
            pl.ws_pen.SetWidth(w);
            pl.ws_pen.SetStyle(s);


            if (p_t.isR())
            {
                size=obj_data[indx].kol;
                arr=obj_data[indx].mas;

                pl.SetArray(size);
                for (int i = 0; i < size; i++)
                {

                    pl.array[i].SetX(arr[i]);
                    pl.array[i].SetY(arr[i+1]);
                }






                pl.draw(ui->widget->im, size);
                repaint();

            }

            break;


        }
        case 7://полигон
        {   points_table pol_t;
            polygon pol;
            int w;


            int a,r,g,b,s,r1,g1,b1,a1,s_b;
            QColor color;
            obj_data[indx].my_brush.GetCol(r1,g1,b1,a1);
            s_b=obj_data[indx].my_brush.GetStyle();
            obj_data[indx].my_pen.GetCol(r,g,b,a);
            w=obj_data[indx].my_pen.GetWidth();
            s=obj_data[indx].my_pen.GetStyle();

            pol.ws_pen.SetCol(r,g,b,a);
            pol.ws_pen.SetWidth(w);
            pol.ws_pen.SetStyle(s);
            pol.ws_brush.SetStyle(s_b);
            pol.ws_brush.SetCol(r1,g1,b1,a1);


            if (pol_t.isR())
            {
                size=obj_data[indx].kol1;
                arr=obj_data[indx].mas1;

                pol.SetArray(size);
                for (int i = 0; i < size; i++)
                {

                    pol.array1[i].SetX(arr[i]);
                    pol.array1[i].SetY(arr[i+1]);
                }

                pol.draw(ui->widget->im, size);
                repaint();

            }

            break;


        }
        }

    }
}


void MainWindow::on_ClearButton_clicked()//очищение виджета
{
    ui->widget->im.fill(0);
    repaint();
}

void MainWindow::on_save_clicked()//сохранения файла

{               bool gl_flag = true; // признак успешного формирования массива
                QComboBox * cb;
                int val;
                bool fl;

                if (ui->spinBox->value() == 0)
                {
                    gl_flag=false;
                }

                for (int i = 0; i < ui->spinBox->value(); i++) //рисуем все
                {

                    cb = qobject_cast<QComboBox *>(ui->tableWidget->cellWidget(i*2+1, 0)); //берем комбо бокс ячейки
                    val = cb->currentIndex(); //берем индекс комбо бокса

                    switch (val)
                    {
                    case 0: //пиксель
                    {
                        ui->tableWidget->item(i*2+1, 1)->text().toInt(&fl);
                        if (fl)
                        {
                            ui->tableWidget->item(i*2+1, 2)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            gl_flag=true;
                        }
                        else
                        {
                            ui->tableWidget->selectRow(i*2+1);
                            ui->tableWidget->scrollToItem(ui->tableWidget->item(i*2+1, 0));

                            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения для точки");  //злобно (добро) ругательное сообщение
                            gl_flag=false;
                        }


                        break;
                    }
                    case 1://линия
                    {
                        ui->tableWidget->item(i*2+1, 1)->text().toInt(&fl);
                        if (fl)
                        {
                            ui->tableWidget->item(i*2+1, 2)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            ui->tableWidget->item(i*2+1, 3)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            ui->tableWidget->item(i*2+1, 4)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            gl_flag=true;
                        }
                        else
                        {
                            ui->tableWidget->selectRow(i*2+1);
                            ui->tableWidget->scrollToItem(ui->tableWidget->item(i*2+1, 0));
                            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения для линии");  //злобно (добро) ругательное сообщение
                            gl_flag=false;
                        }


                        break;

                    }
                    case 2://прямоугольник
                    {
                        ui->tableWidget->item(i*2+1, 1)->text().toInt(&fl);
                        if (fl)
                        {
                            ui->tableWidget->item(i*2+1, 2)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            ui->tableWidget->item(i*2+1, 3)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            ui->tableWidget->item(i*2+1, 4)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            gl_flag=true;
                        }
                        else
                        {
                            ui->tableWidget->selectRow(i*2+1);
                            ui->tableWidget->scrollToItem(ui->tableWidget->item(i*2+1, 0));
                            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения для прямоугольника");  //злобно (добро) ругательное сообщение
                            gl_flag=false;
                        }


                        break;
                    }
                    case 3://круг
                    {
                        int n=ui->tableWidget->item(i*2+1, 1)->text().toInt(&fl);
                        if (fl )
                        {
                            n=ui->tableWidget->item(i*2+1, 2)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            n=ui->tableWidget->item(i*2+1, 3)->text().toInt(&fl);
                        }

                        if (fl && n>=0)
                        {
                            gl_flag=true;
                        }
                        else
                        {
                            ui->tableWidget->selectRow(i*2+1);
                            ui->tableWidget->scrollToItem(ui->tableWidget->item(i*2+1, 0));
                            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения для круга");  //злобно (добро) ругательное сообщение
                            gl_flag=false;
                        }


                        break;
                    }
                    case 4://эллипс
                    {


                        int n=ui->tableWidget->item(i*2+1, 1)->text().toInt(&fl);
                        if (fl)
                        {
                            n=ui->tableWidget->item(i*2+1, 2)->text().toInt(&fl);
                        }
                        if (fl )
                        {
                            n=ui->tableWidget->item(i*2+1, 3)->text().toInt(&fl);
                        }
                        if (fl && n>=0)
                        {
                            n=ui->tableWidget->item(i*2+1, 4)->text().toInt(&fl);
                        }
                        if (fl && n>=0)
                        {
                            gl_flag=true;
                        }
                        else
                        {
                            ui->tableWidget->selectRow(i*2+1);
                            ui->tableWidget->scrollToItem(ui->tableWidget->item(i*2+1, 0));
                            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения для эллипса");  //злобно (добро) ругательное сообщение
                            gl_flag=false;
                        }


                        break;
                    }
                    case 5://дуга
                    {
                        int n=ui->tableWidget->item(i*2+1, 1)->text().toInt(&fl);
                        if (fl)
                        {
                            n=ui->tableWidget->item(i*2+1, 2)->text().toInt(&fl);
                        }
                        if (fl)
                        {
                            n=ui->tableWidget->item(i*2+1, 3)->text().toInt(&fl);
                        }
                        if (fl && n>=0)
                        {
                            n=ui->tableWidget->item(i*2+1, 4)->text().toInt(&fl);
                        }
                        if (fl && n>=0)
                        {
                            n=ui->tableWidget->item(i*2+1, 5)->text().toInt(&fl);
                        }
                        if (fl && n>=-360 && n<=360)
                        {
                            n=ui->tableWidget->item(i*2+1, 6)->text().toInt(&fl);
                        }
                        if (fl && n>=-360 && n<=360)
                        {
                            gl_flag=true;
                        }
                        else
                        {
                            ui->tableWidget->selectRow(i*2+1);
                            ui->tableWidget->scrollToItem(ui->tableWidget->item(i*2+1, 0));
                            QMessageBox::warning(this, "Ошибка", "Введены некорректные значения для дуги");  //злобно (добро) ругательное сообщение
                            gl_flag=false;
                        }


                        break;
                    }
                    }

                }

                if (gl_flag) //если массив сформирован
                {
                    QString filename;
                    filename = QFileDialog::getSaveFileName(this, "Сохранить в формате BIN", "C:\\Users\\student\\Documents", "Binary files (*.bin)");

                    if (filename.isEmpty())
                    {
                        QMessageBox::information(this, "Ошибка", "Файл не выбран", QMessageBox::Ok);
                    }
                    else
                    {

                        QFile file;
                        char * mas = new char[sizeof(int)];
                        file.setFileName(filename);
                        file.open(QIODevice::WriteOnly);

                        QComboBox * cb;
                        int cb_val;
                        int val2;
                        bool flag;
                        int indx;
                        int size_tabl=ui->spinBox->value()*2;
                        for (int i=1; i<size_tabl;i=i+2)
                        {
                            cb = qobject_cast<QComboBox *>(ui->tableWidget->cellWidget(i,0));
                            cb_val=cb->currentIndex();
                            memcpy(mas,&cb_val,sizeof(int));
                            file.write(mas,sizeof(int));

                            switch (cb_val)
                            {
                            case 0: //точка
                            {
                                val2=ui->tableWidget->item(i,1)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат точки");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //сохраняем значение X
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,2)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат точки");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); // сохраняем значение Y
                                file.write(mas,sizeof(int));

                                indx=(i-1)/2;
                                int a,r,g,b;
                                //сохраняем параметры цвета
                                obj_data[indx].my_pen.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));
                                break;
                            }
                            case 1: //Линия
                            {
                                val2=ui->tableWidget->item(i,1)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат линии");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,2)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат линии");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,3)->text().toInt(&flag);
                                if (!flag)
                                {
                                    QMessageBox::information(this,"Ошибка","Неверные значения координат линии");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X2
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,4)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат линии");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y2
                                file.write(mas,sizeof(int));

                                indx=(i-1)/2;
                                int a,r,g,b,n_s,n_w;
                                obj_data[indx].my_pen.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_pen.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_w=obj_data[indx].my_pen.GetWidth();
                                memcpy(mas,&n_w,sizeof(int));
                                file.write(mas,sizeof(int));
                                break;
                            }
                            case 2:  // прямоугольник
                            {
                                val2=ui->tableWidget->item(i,1)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат прямоугольника");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,2)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат прямоугольника");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,3)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат прямоугольника");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X2
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,4)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат прямоугольника");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y2
                                file.write(mas,sizeof(int));

                                indx=(i-1)/2;
                                int a,r,g,b,n_s,n_w;
                                //цвет обводки
                                obj_data[indx].my_pen.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));

                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));

                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));

                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                //стиль обводки
                                n_s=obj_data[indx].my_pen.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_w=obj_data[indx].my_pen.GetWidth();
                                memcpy(mas,&n_w,sizeof(int));
                                file.write(mas,sizeof(int));

                                //цвет и стиль заливки
                                obj_data[indx].my_brush.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));

                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));

                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));

                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_brush.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));
                                break;
                            }
                            case 3: // круг
                            {
                                val2=ui->tableWidget->item(i,1)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат круга");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,2)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат круга");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,3)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат круга");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //R
                                file.write(mas,sizeof(int));

                                indx=(i-1)/2;
                                int a,r,g,b,n_s,n_w;
                                //цвет обводки
                                obj_data[indx].my_pen.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_pen.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_w=obj_data[indx].my_pen.GetWidth();
                                memcpy(mas,&n_w,sizeof(int));
                                file.write(mas,sizeof(int));

                                obj_data[indx].my_brush.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_brush.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));


                                break;
                            }
                            case 4: // эллипс
                            {
                                val2=ui->tableWidget->item(i,1)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат эллипса");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,2)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат эллипса");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,3)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат эллипса");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X2
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,4)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат эллипса");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y2
                                file.write(mas,sizeof(int));

                                indx=(i-1)/2;
                                int a,r,g,b,n_s,n_w;

                                //запись цвета обводки и заливки, их стилей
                                obj_data[indx].my_pen.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_pen.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_w=obj_data[indx].my_pen.GetWidth();
                                memcpy(mas,&n_w,sizeof(int));
                                file.write(mas,sizeof(int));

                                obj_data[indx].my_brush.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_brush.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));
                                break;
                            }
                            case 5: //дуга
                            {
                                val2=ui->tableWidget->item(i,1)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат дуги");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,2)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат дуги");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y1
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,3)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат дуги");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //X2
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,4)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат дуги");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //Y2
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,5)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //st angl
                                file.write(mas,sizeof(int));

                                val2=ui->tableWidget->item(i,6)->text().toInt(&flag);
                                if (!flag)
                                {
                                    //QMessageBox::information(this,"Ошибка","Неверные значения координат дуги");
                                    delete [] mas;
                                    file.close();
                                    file.remove();
                                    return;
                                }
                                memcpy(mas,&val2,sizeof(int)); //sp angl
                                file.write(mas,sizeof(int));

                                indx=(i-1)/2;
                                int a,r,g,b,n_s,n_w;
                                obj_data[indx].my_pen.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_pen.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_w=obj_data[indx].my_pen.GetWidth();
                                memcpy(mas,&n_w,sizeof(int));
                                file.write(mas,sizeof(int));
                                break;
                            }
                            case 6: //ломаная
                            {
                                indx=(i-1)/2;
                                int a,r,g,b,n_s,n_w;
                                obj_data[indx].my_pen.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_pen.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_w=obj_data[indx].my_pen.GetWidth();
                                memcpy(mas,&n_w,sizeof(int));
                                file.write(mas,sizeof(int));

                                val2=obj_data[indx].kol;
                                memcpy(mas,&val2,sizeof(int));
                                file.write(mas,sizeof(int));
                                int kol2=val2+val2;
                                for (int j=0;j<kol2;j++)
                                {
                                    val2=obj_data[indx].mas[j];
                                    memcpy(mas,&val2,sizeof(int));
                                    file.write(mas,sizeof(int));
                                }


                                break;
                            }
                            case 7: // многоугольник
                            {
                                indx=(i-1)/2;
                                int a,r,g,b,n_s,n_w;
                                obj_data[indx].my_pen.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_pen.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_w=obj_data[indx].my_pen.GetWidth();
                                memcpy(mas,&n_w,sizeof(int));
                                file.write(mas,sizeof(int));

                                obj_data[indx].my_brush.GetCol(a,r,g,b);
                                memcpy(mas,&a,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&r,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&g,sizeof(int));
                                file.write(mas,sizeof(int));
                                memcpy(mas,&b,sizeof(int));
                                file.write(mas,sizeof(int));

                                n_s=obj_data[indx].my_brush.GetStyle();
                                memcpy(mas,&n_s,sizeof(int));
                                file.write(mas,sizeof(int));

                                val2=obj_data[indx].kol;
                                memcpy(mas,&val2,sizeof(int));
                                file.write(mas,sizeof(int));
                                int kol2=val2+val2;
                                for (int j=0;j<kol2;j++)
                                {
                                    val2=obj_data[indx].mas[j];
                                    memcpy(mas,&val2,sizeof(int));
                                    file.write(mas,sizeof(int));
                                }


                                break;
                            }

                            }
                        }

                        file.close();
                        delete [] mas;
                    }
                }
}

void MainWindow::on_load_clicked()//загрузка файла
{           QString filename;//имя файла
            filename = QFileDialog::getOpenFileName(this, "Открыть в формате BIN", "C:\\Users\\student\\Documents", "Binary files (*.bin)");

            if (filename.isEmpty())
            {
                QMessageBox::information(this, "Ошибка", "Файл не выбран.", QMessageBox::Ok);
            }
            else
            {
                QFile file;
                char * mas = new char[sizeof(int)];
                file.setFileName(filename);
                file.open(QIODevice::ReadOnly);

                int size;
                int val;
                int val2;
                int indx=0;
                int row=0;
                QComboBox * cb;
                ui->spinBox->setValue(0);
                while (!file.atEnd())
                {
                    file.read(mas,sizeof(int));
                    memcpy(&val,mas,size_t(sizeof(int)));

                    row = indx+indx+1;
                    //ui->spinBox->setValue(indx+1);
                    size=indx+1;

                    if (size<=0 || size>20) //если первое число указано неверно
                    {
                        QMessageBox::information(this,"Ошибка","Неверный формат файла1");
                        file.close();
                        delete [] mas;
                        return;
                    }
                    else
                    {

                        if ((file.size()%4 !=0)) // проверка размеров по байтам
                        {
                            QMessageBox::information(this,"Ошибка","Неверный формат файла2");
                            file.close();
                            delete [] mas;
                            return;
                        }
                        else
                        {
                            try
                            {
                                ui->spinBox->setValue(size);
                            }
                            catch (...)
                            {
                                QMessageBox::information(this,"Ошибка","Неверный формат файла");
                                file.close();
                                delete [] mas;
                                return;
                            }
                            cb = qobject_cast<QComboBox *>(ui->tableWidget->cellWidget(row,0));

                            cb->setCurrentIndex(val);

                            switch (val)
                            {
                            case 0: //точка
                            {
                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X
                                ui->tableWidget->item(row,1)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y
                                ui->tableWidget->item(row,2)->setText(QString::number(val2));

                                int a,r,g,b;
                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].my_pen.SetColor(a,r,g,b);
                                break;
                            }
                            case 1: //Линия
                            {
                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X1
                                ui->tableWidget->item(row,1)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y1
                                ui->tableWidget->item(row,2)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X2
                                ui->tableWidget->item(row,3)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y2
                                ui->tableWidget->item(row,4)->setText(QString::number(val2));

                                int a,r,g,b,n_s,n_w;
                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].my_pen.SetCol(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].my_pen.SetStyle(n_s);

                                file.read(mas,sizeof(int));
                                memcpy(&n_w,mas,sizeof(int));
                                obj_data[indx].my_pen.SetWidth(n_w);
                                break;

                            }
                            case 2: // прямоугольник
                            {
                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X1
                                ui->tableWidget->item(row,1)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y1
                                ui->tableWidget->item(row,2)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X2
                                ui->tableWidget->item(row,3)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y2
                                ui->tableWidget->item(row,4)->setText(QString::number(val2));

                                int a,r,g,b,n_s,n_w;
                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mpen.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mpen.SetStyle(n_s);

                                file.read(mas,sizeof(int));
                                memcpy(&n_w,mas,sizeof(int));
                                obj_data[indx].mpen.SetWidth(n_w);

                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mbrush.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mbrush.SetStyle(n_s);
                                break;
                            }
                            case 3: // круг
                            {
                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X1
                                ui->tableWidget->item(row,1)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y1
                                ui->tableWidget->item(row,2)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //R
                                ui->tableWidget->item(row,3)->setText(QString::number(val2));

                                int a,r,g,b,n_s,n_w;
                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mpen.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mpen.SetStyle(n_s);

                                file.read(mas,sizeof(int));
                                memcpy(&n_w,mas,sizeof(int));
                                obj_data[indx].mpen.SetWidth(n_w);

                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mbrush.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mbrush.SetStyle(n_s);
                                break;
                            }
                            case 4: // эллипс
                            {
                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X1
                                ui->tableWidget->item(row,1)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y1
                                ui->tableWidget->item(row,2)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X2
                                ui->tableWidget->item(row,3)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y2
                                ui->tableWidget->item(row,4)->setText(QString::number(val2));

                                int a,r,g,b,n_s,n_w;
                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mpen.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mpen.SetStyle(n_s);

                                file.read(mas,sizeof(int));
                                memcpy(&n_w,mas,sizeof(int));
                                obj_data[indx].mpen.SetWidth(n_w);

                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mbrush.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mbrush.SetStyle(n_s);
                                break;
                            }
                            case 5: // дуга
                            {
                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X1
                                ui->tableWidget->item(row,1)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y1
                                ui->tableWidget->item(row,2)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //X2
                                ui->tableWidget->item(row,3)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //Y2
                                ui->tableWidget->item(row,4)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //st angl
                                ui->tableWidget->item(row,5)->setText(QString::number(val2));

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int)); //sp angl
                                ui->tableWidget->item(row,6)->setText(QString::number(val2));

                                int a,r,g,b,n_s,n_w;
                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mpen.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mpen.SetStyle(n_s);

                                file.read(mas,sizeof(int));
                                memcpy(&n_w,mas,sizeof(int));
                                obj_data[indx].mpen.SetWidth(n_w);
                                break;
                            }
                            case 6: //ломанная
                            {
                                int a,r,g,b,n_s,n_w;
                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mpen.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mpen.SetStyle(n_s);
                                file.read(mas,sizeof(int));
                                memcpy(&n_w,mas,sizeof(int));
                                obj_data[indx].mpen.SetWidth(n_w);

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int));
                                obj_data[indx].kol=val2;


                                if (val2>0)
                                {
                                    int kol2=val2+val2;

                                    obj_data[indx].mas = new int[kol2];
                                    for (int j=0;j<kol2;j++)
                                    {
                                        file.read(mas,sizeof(int));
                                        memcpy(&val2,mas,sizeof(int));
                                        obj_data[indx].mas[j]=val2;
                                    }
                                }

                                break;

                            }
                            case 7: //многоугольник
                            {
                                int a,r,g,b,n_s,n_w;
                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mpen.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mpen.SetStyle(n_s);

                                file.read(mas,sizeof(int));
                                memcpy(&n_w,mas,sizeof(int));
                                obj_data[indx].mpen.SetWidth(n_w);

                                file.read(mas,sizeof(int));
                                memcpy(&a,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&r,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&g,mas,sizeof(int));
                                file.read(mas,sizeof(int));
                                memcpy(&b,mas,sizeof(int));
                                obj_data[indx].mbrush.SetColor(a,r,g,b);

                                file.read(mas,sizeof(int));
                                memcpy(&n_s,mas,sizeof(int));
                                obj_data[indx].mbrush.SetStyle(n_s);

                                file.read(mas,sizeof(int));
                                memcpy(&val2,mas,sizeof(int));
                                obj_data[indx].kol=val2;

                                if (val2>0)
                                {
                                    int kol2=val2+val2;

                                    obj_data[indx].mas = new int[kol2];
                                    for (int j=0;j<kol2;j++)
                                    {
                                        file.read(mas,sizeof(int));
                                        memcpy(&val2,mas,sizeof(int));
                                        obj_data[indx].mas[j]=val2;
                                    }
                                }

                                break;
                            }

                            }
                            indx++;
                        }
                    }
                }
                file.close();
                on_pushButton_draw_clicked();
                delete [] mas;
            }
}
void MainWindow::SetWhite()
{   int  size_tabl=ui->spinBox->value()*2;
    for (int row=1; row<size_tabl;row=row+2)
    {
        if (ui->tableWidget->item(row,1)==nullptr)
        {
            QTableWidgetItem*ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(row,1,ti);
            ui->tableWidget->item(row, 1)->setBackground(Qt::white);
        }
        if (ui->tableWidget->item(row,2)==nullptr)
        {
            QTableWidgetItem*ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(row,2,ti);
            ui->tableWidget->item(row, 2)->setBackground(Qt::white);
        }
        if (ui->tableWidget->item(row,3)==nullptr)
        {
            QTableWidgetItem*ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(row,3,ti);
            ui->tableWidget->item(row, 3)->setBackground(Qt::white);
        }
        if (ui->tableWidget->item(row,4)==nullptr)
        {
            QTableWidgetItem*ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(row,4,ti);
            ui->tableWidget->item(row, 4)->setBackground(Qt::white);
        }
        if (ui->tableWidget->item(row,5)==nullptr)
        {
            QTableWidgetItem*ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(row,5,ti);
            ui->tableWidget->item(row, 5)->setBackground(Qt::white);
        }
        if (ui->tableWidget->item(row,6)==nullptr)
        {
            QTableWidgetItem*ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(row,6,ti);
            ui->tableWidget->item(row, 6)->setBackground(Qt::white);
        }
        if (ui->tableWidget->item(row,7)==nullptr)
        {
            QTableWidgetItem*ti;
            ti=new QTableWidgetItem;
            ui->tableWidget->setItem(row,7,ti);
            ui->tableWidget->item(row, 7)->setBackground(Qt::white);
        }

    }
}
//void MainWindow::on_tableWidget_cellChanged(int row, int column)
//{   /*int  size_tabl=ui->spinBox->value()*2;


//    int i = 0;
//    int x;
//    int y;
//    int x1;
//    int y1;
//    int an1;
//    int an2;
//    bool flag;
//    bool flag1;
//    bool flag2;
//    bool flag3;
//    QString str;

////    ui->tableWidget->item(row, 3)->setBackground(Qt::white);
////    ui->tableWidget->item(row, 4)->setBackground(Qt::white);
////    ui->tableWidget->item(row, 5)->setBackground(Qt::white);
////    ui->tableWidget->item(row, 6)->setBackground(Qt::white);
////    ui->tableWidget->item(row, 7)->setBackground(Qt::white);
//    for (int row=1; row<size_tabl;row=row+2)
//    {
//        if (isPixel)
//        {
//            if (ui->tableWidget->item(row,1)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,1,ti);
//            }
//            if (ui->tableWidget->item(row,2)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,2,ti);
//            }
//            if (ui->tableWidget->item(row,3)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,3,ti);
//            }
//            if (ui->tableWidget->item(row,4)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,4,ti);
//            }
//            if (ui->tableWidget->item(row,5)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,5,ti);
//            }
//            if (ui->tableWidget->item(row,6)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,6,ti);
//            }
//            if (ui->tableWidget->item(row,7)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,7,ti);
//            }
//            ui->tableWidget->item(row, 3)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 4)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 5)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 6)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 7)->setBackground(Qt::white);
//            int x = ui->tableWidget->item(row, 1)->text().toInt(&flag);
//            int y = ui->tableWidget->item(row, 2)->text().toInt(&flag1);


//            if (flag && x>=0) // если значение в клетке конвертировалось в Int
//            {
//                ui->tableWidget->item(row, 1)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 1)->setBackground(Qt::red);

//            }
//            if (flag1 && y>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 2)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 2)->setBackground(Qt::red);

//            }
//        }
//        else if(ifLine)
//        {   SetWhite();
//            if (ui->tableWidget->item(row,1)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,1,ti);
//            }
//            if (ui->tableWidget->item(row,2)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,2,ti);
//            }
//            if (ui->tableWidget->item(row,3)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,3,ti);
//            }
//            if (ui->tableWidget->item(row,4)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,4,ti);
//            }
//            if (ui->tableWidget->item(row,5)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,5,ti);
//            }
//            if (ui->tableWidget->item(row,6)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,6,ti);
//            }
//            if (ui->tableWidget->item(row,7)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,7,ti);
//            }

//            ui->tableWidget->item(row, 5)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 6)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 7)->setBackground(Qt::white);
//            int x = ui->tableWidget->item(row, 1)->text().toInt(&flag);
//            int y = ui->tableWidget->item(row, 2)->text().toInt(&flag1);
//            int x1 = ui->tableWidget->item(row, 3)->text().toInt(&flag2);
//            int y1 = ui->tableWidget->item(row, 4)->text().toInt(&flag3);

//            if (flag && x>=0) // если значение в клетке конвертировалось в Int
//            {
//                ui->tableWidget->item(row, 1)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 1)->setBackground(Qt::red);

//            }
//            if (flag1 && y>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 2)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 2)->setBackground(Qt::red);

//            }
//            if (flag2 && x1>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 3)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 3)->setBackground(Qt::red);

//            }
//            if (flag3 && y1>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 4)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 4)->setBackground(Qt::red);

//            }


//        }
//        else if(isRect)
//        {if (ui->tableWidget->item(row,1)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,1,ti);
//            }
//            if (ui->tableWidget->item(row,2)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,2,ti);
//            }
//            if (ui->tableWidget->item(row,3)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,3,ti);
//            }
//            if (ui->tableWidget->item(row,4)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,4,ti);
//            }
//            if (ui->tableWidget->item(row,5)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,5,ti);
//            }
//            if (ui->tableWidget->item(row,6)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,6,ti);
//            }
//            if (ui->tableWidget->item(row,7)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,7,ti);
//            }
//            ui->tableWidget->item(row, 5)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 6)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 7)->setBackground(Qt::white);
//            int x = ui->tableWidget->item(row, 1)->text().toInt(&flag);
//            int y = ui->tableWidget->item(row, 2)->text().toInt(&flag1);
//            int x1 = ui->tableWidget->item(row, 3)->text().toInt(&flag2);
//            int y1 = ui->tableWidget->item(row, 4)->text().toInt(&flag3);

//            if (flag && x>=0) // если значение в клетке конвертировалось в Int
//            {
//                ui->tableWidget->item(row, 1)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 1)->setBackground(Qt::red);

//            }
//            if (flag1 && y>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 2)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 2)->setBackground(Qt::red);

//            }
//            if (flag2 && x1>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 3)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 3)->setBackground(Qt::red);

//            }
//            if (flag3 && y1>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 4)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 4)->setBackground(Qt::red);

//            }

//        }
//        else if(isSphere)
//        {if (ui->tableWidget->item(row,1)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,1,ti);
//            }
//            if (ui->tableWidget->item(row,2)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,2,ti);
//            }
//            if (ui->tableWidget->item(row,3)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,3,ti);
//            }
//            if (ui->tableWidget->item(row,4)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,4,ti);
//            }
//            if (ui->tableWidget->item(row,5)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,5,ti);
//            }
//            if (ui->tableWidget->item(row,6)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,6,ti);
//            }
//            if (ui->tableWidget->item(row,7)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,7,ti);
//            }
//            ui->tableWidget->item(row, 4)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 5)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 6)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 7)->setBackground(Qt::white);


//            int x = ui->tableWidget->item(row, 1)->text().toInt(&flag);
//            int y = ui->tableWidget->item(row, 2)->text().toInt(&flag1);
//            int x1 = ui->tableWidget->item(row, 3)->text().toInt(&flag2);


//            if (flag && x>=0 ) // если значение в клетке конвертировалось в Int
//            {
//                ui->tableWidget->item(row, 1)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 1)->setBackground(Qt::red);

//            }
//            if (flag1 && y>=0 ) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 2)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 2)->setBackground(Qt::red);

//            }
//            if (flag2 && x1>=0 ) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 3)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 3)->setBackground(Qt::red);

//            }

//        }
//        else if(isEllipse)
//        {if (ui->tableWidget->item(row,1)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,1,ti);
//            }
//            if (ui->tableWidget->item(row,2)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,2,ti);
//            }
//            if (ui->tableWidget->item(row,3)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,3,ti);
//            }
//            if (ui->tableWidget->item(row,4)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,4,ti);
//            }
//            if (ui->tableWidget->item(row,5)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,5,ti);
//            }
//            if (ui->tableWidget->item(row,6)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,6,ti);
//            }
//            if (ui->tableWidget->item(row,7)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,7,ti);
//            }
//            ui->tableWidget->item(row, 5)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 6)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 7)->setBackground(Qt::white);
//            int x = ui->tableWidget->item(row, 1)->text().toInt(&flag);
//            int y = ui->tableWidget->item(row, 2)->text().toInt(&flag1);
//            int x1 = ui->tableWidget->item(row, 3)->text().toInt(&flag2);
//            int y1 = ui->tableWidget->item(row, 4)->text().toInt(&flag3);

//            if (flag && x>=0 ) // если значение в клетке конвертировалось в Int
//            {
//                ui->tableWidget->item(row, 1)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 1)->setBackground(Qt::red);

//            }
//            if (flag1 && y>=0 ) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 2)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 2)->setBackground(Qt::red);

//            }
//            if (flag2 && x1>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 3)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 3)->setBackground(Qt::red);

//            }
//            if (flag3 && y1>=0 ) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 4)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 4)->setBackground(Qt::red);

//            }

//        }
//        else if(isArc)
//        {if (ui->tableWidget->item(row,1)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,1,ti);
//            }
//            if (ui->tableWidget->item(row,2)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,2,ti);
//            }
//            if (ui->tableWidget->item(row,3)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,3,ti);
//            }
//            if (ui->tableWidget->item(row,4)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,4,ti);
//            }
//            if (ui->tableWidget->item(row,5)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,5,ti);
//            }
//            if (ui->tableWidget->item(row,6)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,6,ti);
//            }
//            if (ui->tableWidget->item(row,7)==nullptr)
//            {
//                QTableWidgetItem*ti;
//                ti=new QTableWidgetItem;
//                ui->tableWidget->setItem(row,7,ti);
//            }
//            int x = ui->tableWidget->item(row, 1)->text().toInt(&flag);
//            int y = ui->tableWidget->item(row, 2)->text().toInt(&flag1);
//            int x1 = ui->tableWidget->item(row, 3)->text().toInt(&flag2);
//            int y1 = ui->tableWidget->item(row, 4)->text().toInt(&flag3);
//            int an1 = ui->tableWidget->item(row, 5)->text().toInt(&flag2);
//            int an2= ui->tableWidget->item(row, 6)->text().toInt(&flag3);

//            if (flag && x>=0) // если значение в клетке конвертировалось в Int
//            {
//                ui->tableWidget->item(row, 1)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 1)->setBackground(Qt::red);

//            }
//            if (flag1 && y>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 2)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 2)->setBackground(Qt::red);

//            }
//            if (flag2 && x1>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 3)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 3)->setBackground(Qt::red);

//            }
//            if (flag3 && y1>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 4)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 4)->setBackground(Qt::red);

//            }
//            if (flag3 && an1>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 5)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 5)->setBackground(Qt::red);

//            }
//            if (flag3 && an2>=0) // если значение в клетке конвертировалось в Int f
//            {
//                ui->tableWidget->item(row, 6)->setBackground(Qt::white);

//            }
//            else {// если значение в клетке не конвертировалось в Int
//                ui->tableWidget->item(row, 6)->setBackground(Qt::red);

//            }


//        }
//        else if(isPolyline)
//        {
//            ui->tableWidget->item(row, 1)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 2)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 3)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 4)->setBackground(Qt::white);
//        }
//        else if(isPolygon)
//        {
//            ui->tableWidget->item(row, 1)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 2)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 3)->setBackground(Qt::white);
//            ui->tableWidget->item(row, 4)->setBackground(Qt::white);
//        }



//    }*/
//}


