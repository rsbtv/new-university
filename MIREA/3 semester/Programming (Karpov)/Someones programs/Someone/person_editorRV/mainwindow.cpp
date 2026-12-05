#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->pushButton_clear->click();

    ui->lineEdit_name->setMaxLength(20);//максимальная длина строки
    ui->lineEdit_str->setMaxLength(2);

    ui->lineEdit_scoreleft->setReadOnly(true);//запрет изменений очков пользователем

    //инициализация массивов
    //сила
    mas_str[0][0]=2;//люди мин
    mas_str[0][1]=7;//люди макс
    mas_str[1][0]=1;//эльфы мин
    mas_str[1][1]=4;//эльфы макс
    mas_str[2][0]=2;//гномы мин
    mas_str[2][1]=5;//гномы макс
    mas_str[3][0]=5;//великаны мин
    mas_str[3][1]=10;//великаны макс
    //Остальное сам

    //ловкость
    mas_dex[0][0]=2;//люди мин
    mas_dex[0][1]=6;//люди макс
    mas_dex[1][0]=5;//эльфы мин
    mas_dex[1][1]=10;//эльфы макс
    mas_dex[2][0]=4;//гномы мин
    mas_dex[2][1]=7;//гномы макс
    mas_dex[3][0]=1;//великаны мин
    mas_dex[3][1]=4;//великаны макс

    //интеллект
    mas_intel[0][0]=5;//люди мин
    mas_intel[0][1]=9;//люди макс
    mas_intel[1][0]=4;//эльфы мин
    mas_intel[1][1]=7;//эльфы макс
    mas_intel[2][0]=1;//гномы мин
    mas_intel[2][1]=4;//гномы макс
    mas_intel[3][0]=2;//великаны мин
    mas_intel[3][1]=5;//великаны макс

    //удача
    mas_luck[0][0]=1;//люди мин
    mas_luck[0][1]=4;//люди макс
    mas_luck[1][0]=2;//эльфы мин
    mas_luck[1][1]=5;//эльфы макс
    mas_luck[2][0]=5;//гномы мин
    mas_luck[2][1]=10;//гномы макс
    mas_luck[3][0]=4;//великаны мин
    mas_luck[3][1]=7;//великаны макс

    //классы
    classes[0][0][0]="Воин";
    classes[0][0][1]="Воительница";
    classes[0][1][0]="Мушкетёр";
    classes[0][1][0]="Леди-Мушкетёр";
    classes[0][2][0]="Варвар";
    classes[0][2][1]="Варварша";
    classes[0][3][0]="Стражник";
    classes[0][3][1]="Стражница";
    classes[1][0][0]="Вор";
    classes[1][0][1]="Воровка";
    classes[1][1][0]="Маньяк";
    classes[1][1][1]="Маньячка";
    classes[1][2][0]="Разбойник";
    classes[1][2][1]="Разбойница";
    classes[1][3][0]="Плут";
    classes[1][3][1]="Плутовка";
    classes[2][0][0]="Волшебник";
    classes[2][0][1]="Волшебница";
    classes[2][1][0]="Чародей";
    classes[2][1][1]="Чародейка";
    classes[2][2][0]="Колдун";
    classes[2][2][1]="Колдунья";
    classes[2][3][0]="Шаман";
    classes[2][3][1]="Шаманка";
    classes[3][0][0]="Апостол";
    classes[3][0][1]="Леди-апостол";
    classes[3][1][0]="Пророк";
    classes[3][1][1]="Прорицательница";
    classes[3][2][0]="Демон";
    classes[3][2][1]="Демоница";
    classes[3][3][0]="Ангел-хранитель";
    classes[3][3][1]="Ангел=хранительница";
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clear_clicked()//очистка
{
    ui->lineEdit_name->clear();
    ui->lineEdit_str->clear();
    ui->lineEdit_dex->clear();
    ui->lineEdit_intel->clear();
    ui->lineEdit_luck->clear();

    ui->label_hp_value->clear();
    ui->label_mp_value->clear();
    ui->label_atk_value->clear();
    ui->label_def_value->clear();
    ui->label_class_value->clear();

    ui->radioButton_sexM->setChecked(true);

    ui->lineEdit_scoreleft->setText("20");

    QPalette pal;
    pal.setColor(QPalette::WindowText,Qt::black);
    ui->label_str->setPalette(pal);
    ui->label_dex->setPalette(pal);
    ui->label_intel->setPalette(pal);
    ui->label_luck->setPalette(pal);
    ui->label_name->setPalette(pal);
}

void MainWindow::on_pushButton_create_clicked()//расчет и вывод вторичных характеристик, вывод класса персонажа
{
    QString name;//имя
    int dlina;//длина имени
    bool flag;//признак успешности генерации
    int str,dex,intel,luck;//параметры
    int index_race; //индекс расы

    int pol=0;
    if (ui->radioButton_sexM->isChecked())
    {
        pol=0;
    }
    else if (ui->radioButton_sexW->isChecked())
    {
        pol=1;
    }
    else
    {
        QMessageBox::information(this, "Ошибка", "пол не выбран");
        return;
    }

    index_race=ui->comboBox_race->currentIndex(); //Раса
    name=ui->lineEdit_name->text();
    dlina=name.length();//определили длину имени
    if ((dlina<3)||(dlina>20))
    {
        flag=false;
        QMessageBox::information(this,"Ошибка","Имя должно быть от 3 до 20 символов.",QMessageBox::Ok);
    }
    else
        flag=true;

    //Сила
    str=0;
    if (flag) //Вмнесто вложенных условий
    {
       str=ui->lineEdit_str->text().toInt(&flag);
       if (flag)
       {
          if ((str<mas_str[index_race][0])||(str>mas_str[index_race][1]))
          {
              flag=false;
              QMessageBox::information(this,"Ошибка","\"Сила\" должна быть от"+
                                       QString::number(mas_str[index_race][0])+" до "+
                                       QString::number(mas_str[index_race][1])+".",QMessageBox::Ok);
          }
       }
       else
           QMessageBox::information(this,"Ошибка","Неправильное значение параметра\"Сила\".",QMessageBox::Ok);
    }


    //ТУТ я сам делаю ввод и проверку Ловкости, Интеллекта и Удачи

    //Ловкость
    dex=0;
    if (flag)
    {
        dex=ui->lineEdit_dex->text().toInt(&flag);
        if (flag)
        {
            if ((dex<mas_dex[index_race][0])||(dex>mas_dex[index_race][1]))
            {
                flag=false;
                QMessageBox::information(this,"Ошибка","\"Ловкость\" должна быть от"+
                                         QString::number(mas_dex[index_race][0])+" до "+
                                         QString::number(mas_dex[index_race][1])+".",QMessageBox::Ok);
            }
        }
        else
            QMessageBox::information(this,"Ошибка","Неправильное значение параметра\"Ловкость\".",QMessageBox::Ok);
    }

    //Интеллект
    intel=0;
    if (flag)
    {
        intel=ui->lineEdit_intel->text().toInt(&flag);
        if (flag)
        {
            if ((intel<mas_intel[index_race][0])||(intel>mas_intel[index_race][1]))
            {
                flag=false;
                QMessageBox::information(this,"Ошибка","\"Интеллект\" должна быть от"+
                                         QString::number(mas_intel[index_race][0])+" до "+
                                         QString::number(mas_intel[index_race][1])+".",QMessageBox::Ok);
            }
        }
        else
            QMessageBox::information(this,"Ошибка","Неправильное значение параметра\"Интеллект\".",QMessageBox::Ok);
    }

    //Удача
    luck=0;
    if (flag)
    {
        luck=ui->lineEdit_luck->text().toInt(&flag);
        if (flag)
        {
            if ((luck<mas_luck[index_race][0])||(luck>mas_luck[index_race][1]))
            {
                flag=false;
                QMessageBox::information(this,"Ошибка","\"Удача\" должна быть от"+
                                         QString::number(mas_luck[index_race][0])+" до "+
                                         QString::number(mas_luck[index_race][1])+".",QMessageBox::Ok);
            }
        }
        else
            QMessageBox::information(this,"Ошибка","Неправильное значение параметра\"Удача\".",QMessageBox::Ok);
    }

    //проверка количества очков
    if (flag)
    {
        int scoreleft=20-str-dex-intel-luck;
        ui->lineEdit_scoreleft->setText(QString::number(scoreleft));
        if (scoreleft!=0)
        {
            flag=false;
            if (scoreleft<0)
                QMessageBox::information(this,"Ошибка","Нельзя тратить больше 20 очков.",QMessageBox::Ok);
            else
                QMessageBox::information(this,"Ошибка","Нужно потратить все очки.",QMessageBox::Ok);
        }
    }


    //расчет параметров и вывод результата
    if (flag)
    {
        int hp,mp,atk,def;
        hp=7*str+5*dex+3*luck+intel;
        mp=7*intel+5*luck+3*str+dex;
        atk=7*dex+5*str+3*intel+luck;
        def=7*luck+5*intel+3*dex+str;

        ui->label_hp_value->setNum(hp);
        ui->label_mp_value->setNum(mp);
        ui->label_atk_value->setNum(atk);
        ui->label_def_value->setNum(def);

        //класс самостоятельно

        //ищем максимальную первичную характеристику
        int max1=0;
        if (str>max1)
            max1=str;
        if (dex>max1)
            max1=dex;
        if (intel>max1)
            max1=intel;
        if (luck>max1)
            max1=luck;

        //проверяем, являются ли параметры максимальными
        bool str_max=false;
        bool dex_max=false;
        bool intel_max=false;
        bool luck_max=false;

        int maxes1_count=0;//вводим счетчик максимумов среди первичных характеристик
        if (str==max1)
        {
            str_max=true;
            maxes1_count++;
        }
        if (dex==max1)
        {
            dex_max=true;
            maxes1_count++;
        }
        if (intel==max1)
        {
            intel_max=true;
            maxes1_count++;
        }
        if (luck==max1)
        {
            luck_max=true;
            maxes1_count++;
        }

        //если количество максимумов больше единицы, то устанавливаем единственный максимум в соответствии с максимально возможной характеристикой среди расы
        if (maxes1_count>1)
        {
            if (index_race==0)//для людишек
            {
                //устанавливаем
                str_max=false;
                dex_max=false;
                intel_max=true;
                luck_max=false;
            }
            if (index_race==1)//для эльфиков
            {
                //устанавливаем
                str_max=false;
                dex_max=true;
                intel_max=false;
                luck_max=false;
            }
            if (index_race==2)//для гномов
            {
                //устанавливаем
                str_max=false;
                dex_max=false;
                intel_max=false;
                luck_max=true;
            }
            if (index_race==3)//для великанов
            {
                //устанавливаем
                str_max=true;
                dex_max=false;
                intel_max=false;
                luck_max=false;
            }
        }

        int index_max_firstpar=0;//вводим переменную индекса максимальной первичной характеристики
        if (str_max)
        {
            index_max_firstpar=0;
            if ((dex>=intel) && (dex>=luck))
            {
                classes[0][0][0]="Воин";
                classes[0][0][1]="Воительница";
            }
            else
            {
                classes[0][0][0]="Силач";
                classes[0][0][1]="Силачка";
            }
        }
        else if (dex_max)
        {
            index_max_firstpar=1;
        }
        else if (intel_max)
        {
            index_max_firstpar=2;
        }
        else if (luck_max)
        {
            index_max_firstpar=3;
        }


        //ищем максимальную вторичную характеристику
        int max2=0;
        if (hp>max2)
            max2=hp;
        if (mp>max2)
            max2=mp;
        if (atk>max2)
            max2=atk;
        if (def>max2)
            max2=def;

        //проверяем, являются ли параметры максимальными
        bool hp_max=false;
        bool mp_max=false;
        bool atk_max=false;
        bool def_max=false;

        int maxes2_count=0;//вводим счетчик максимумов среди вторичных характеристик
        if (hp==max2)
        {
            hp_max=true;
            maxes2_count++;
        }
        if (mp==max2)
        {
            mp_max=true;
            maxes2_count++;
        }
        if (atk==max2)
        {
            atk_max=true;
            maxes2_count++;
        }
        if (def==max2)
        {
            def_max=true;
            maxes2_count++;
        }


        //если количество максимумов больше единицы, то выбираем максимальной вторичную характеристику ту,
        //у которой в расчетной формуле максимальная первичная характеристика имеет больший вес
        if (maxes2_count>1)
        {
            if (index_max_firstpar==0)
            {
                hp_max=true;
                mp_max=false;
                atk_max=false;
                def_max=false;
            }
            else if (index_max_firstpar==1)
            {
                hp_max=false;
                mp_max=false;
                atk_max=true;
                def_max=false;
            }
            else if (index_max_firstpar==2)
            {
                hp_max=false;
                mp_max=true;
                atk_max=false;
                def_max=false;
            }
            else if (index_max_firstpar==3)
            {
                hp_max=false;
                mp_max=false;
                atk_max=false;
                def_max=true;
            }
        }

        int index_max_secondpar=0;//вводим переменную индекса максимальной вторичной характеристики
        if (hp_max)
        {
            index_max_secondpar=0;
        }
        else if (mp_max)
        {
            index_max_secondpar=1;
        }
        else if (atk_max)
        {
            index_max_secondpar=2;
        }
        else if (def_max)
        {
            index_max_secondpar=3;
        }

        QString class_name=classes[index_max_firstpar][index_max_secondpar][pol];
        ui->label_class_value->setText(class_name);;//вывод класса
    }
    else
    {//при неверных значениях очищаем результаты
        ui->label_hp_value->clear();
        ui->label_mp_value->clear();
        ui->label_atk_value->clear();
        ui->label_def_value->clear();
        ui->label_class_value->clear();
    }
}

void MainWindow::on_lineEdit_name_textChanged(const QString &)//изменили имя
{
    int dlina;
    dlina=ui->lineEdit_name->text().length();

    QPalette pal1=ui->lineEdit_name->palette();
    QPalette pal2=ui->label_name->palette();
    if ((dlina<3)||(dlina>20))
    {
        pal1.setColor(QPalette::Text,Qt::red);
        pal2.setColor(QPalette::WindowText,Qt::red);
    }
    else
    {
        pal1.setColor(QPalette::Text,Qt::green);
        pal2.setColor(QPalette::WindowText,Qt::green);
    }

    ui->lineEdit_name->setPalette(pal1);
    ui->label_name->setPalette(pal2);

}

void MainWindow::on_lineEdit_str_textChanged(const QString &)//изменили силу
{
    int val=ui->lineEdit_str->text().toInt();
    int index_race=ui->comboBox_race->currentIndex();

    QPalette pal1=ui->lineEdit_str->palette();
    QPalette pal2=ui->label_str->palette();
    if ((val<mas_str[index_race][0])||(val>mas_str[index_race][1]))
    {
        pal1.setColor(QPalette::Text,Qt::red);
    }
    else
    {
        pal1.setColor(QPalette::Text,Qt::green);
    }

    if ((val<mas_str[index_race][0])||(val>mas_str[index_race][1]))
    {
        pal2.setColor(QPalette::WindowText,Qt::black);
    }
    else if (val>=1 && val<=3)
    {
        pal2.setColor(QPalette::WindowText,Qt::red);
    }
    else if (val>=4 && val<=7)
    {
        pal2.setColor(QPalette::WindowText,Qt::yellow);
    }
    else if (val>=8 && val<=10)
    {
        pal2.setColor(QPalette::WindowText,Qt::green);
    }

    ui->lineEdit_str->setPalette(pal1);
    ui->label_str->setPalette(pal2);

    calc_score();
}

void MainWindow::calc_score()//расчет и проверка очков
{
    int str,dex,intel,luck,score_left;

    str=ui->lineEdit_str->text().toInt();
    dex=ui->lineEdit_dex->text().toInt();
    intel=ui->lineEdit_intel->text().toInt();
    luck=ui->lineEdit_luck->text().toInt();

    score_left=20-str-dex-intel-luck;

    QPalette pal=ui->lineEdit_scoreleft->palette();
    QColor col;
    col.setRgb(70,112,150);
    if (score_left!=0)
        pal.setColor(QPalette::Text,col);
    else
        pal.setColor(QPalette::Text,Qt::green);

    ui->lineEdit_scoreleft->setPalette(pal);
    ui->lineEdit_scoreleft->setText(QString::number(score_left));

}

void MainWindow::on_lineEdit_dex_textChanged(const QString &)//изменили ловкость
{
    int val=ui->lineEdit_dex->text().toInt();
    int index_race=ui->comboBox_race->currentIndex();

    QPalette pal1=ui->lineEdit_dex->palette();
    QPalette pal2=ui->label_dex->palette();
    if ((val<mas_dex[index_race][0])||(val>mas_dex[index_race][1]))
    {
        pal1.setColor(QPalette::Text,Qt::red);
    }
    else
    {
        pal1.setColor(QPalette::Text,Qt::green);
    }

    if ((val<mas_dex[index_race][0])||(val>mas_dex[index_race][1]))
    {
        pal2.setColor(QPalette::WindowText,Qt::black);
    }
    else if (val>=1 && val<=3)
    {
        pal2.setColor(QPalette::WindowText,Qt::red);
    }
    else if (val>=4 && val<=7)
    {
        pal2.setColor(QPalette::WindowText,Qt::yellow);
    }
    else if (val>=8 && val<=10)
    {
        pal2.setColor(QPalette::WindowText,Qt::green);
    }

    ui->lineEdit_dex->setPalette(pal1);
    ui->label_dex->setPalette(pal2);

    calc_score();
}

void MainWindow::on_lineEdit_intel_textChanged(const QString &)//изменили интеллект
{
    int val=ui->lineEdit_intel->text().toInt();
    int index_race=ui->comboBox_race->currentIndex();

    QPalette pal1=ui->lineEdit_intel->palette();
    QPalette pal2=ui->label_intel->palette();
    if ((val<mas_intel[index_race][0])||(val>mas_intel[index_race][1]))
    {
        pal1.setColor(QPalette::Text,Qt::red);
    }
    else
    {
        pal1.setColor(QPalette::Text,Qt::green);
    }

    if ((val<mas_intel[index_race][0])||(val>mas_intel[index_race][1]))
    {
        pal2.setColor(QPalette::WindowText,Qt::black);
    }
    else if (val>=1 && val<=3)
    {
        pal2.setColor(QPalette::WindowText,Qt::red);
    }
    else if (val>=4 && val<=7)
    {
        pal2.setColor(QPalette::WindowText,Qt::yellow);
    }
    else if (val>=8 && val<=10)
    {
        pal2.setColor(QPalette::WindowText,Qt::green);
    }

    ui->lineEdit_intel->setPalette(pal1);
    ui->label_intel->setPalette(pal2);

    calc_score();
}

void MainWindow::on_lineEdit_luck_textChanged(const QString &)//изменили удачу
{
    int val=ui->lineEdit_luck->text().toInt();
    int index_race=ui->comboBox_race->currentIndex();

    QPalette pal1=ui->lineEdit_luck->palette();
    QPalette pal2=ui->label_luck->palette();
    if ((val<mas_luck[index_race][0])||(val>mas_luck[index_race][1]))
    {
        pal1.setColor(QPalette::Text,Qt::red);
    }
    else
    {
        pal1.setColor(QPalette::Text,Qt::green);
    }

    if ((val<mas_luck[index_race][0])||(val>mas_luck[index_race][1]))
    {
        pal2.setColor(QPalette::WindowText,Qt::black);
    }
    else if (val>=1 && val<=3)
    {
        pal2.setColor(QPalette::WindowText,Qt::red);
    }
    else if (val>=4 && val<=7)
    {
        pal2.setColor(QPalette::WindowText,Qt::yellow);
    }
    else if (val>=8 && val<=10)
    {
        pal2.setColor(QPalette::WindowText,Qt::green);
    }

    ui->lineEdit_luck->setPalette(pal1);
    ui->label_luck->setPalette(pal2);

    calc_score();
}

void MainWindow::on_comboBox_race_currentIndexChanged(int)//смена цвета при смене расы
{
    on_lineEdit_str_textChanged("");
    on_lineEdit_dex_textChanged("");
    on_lineEdit_intel_textChanged("");
    on_lineEdit_luck_textChanged("");
}

