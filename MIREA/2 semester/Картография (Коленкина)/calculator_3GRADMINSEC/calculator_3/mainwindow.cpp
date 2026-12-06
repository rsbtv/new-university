#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //    ui->label_error->setVisible(false); //прячу сообщение об ошибке
    //    ui->label_res->hide();// другой способ спрятать
    //отключаем, так как они есть в обработке клика
    ui->radioButton_Sum->click();//имитация клика мыши на радиокнопке
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_radioButton_Sum_clicked()//настраиваем интерфейс сложение
{
    ui->label_OP1->setText("Слагаемое 1");
    ui->label_OP2->setText("Слагаемое 2");
    ui->pushButton->setText("Сумма");
    ui->label_Error->setVisible(false); //прячу сообщение об ошибке
    ui->label_Res->hide(); // прячем результат
    ui->lineEdit_OP2->setVisible(true);
    ui->label_OP2->setVisible(true);
    ui->label_Measure->setVisible(false);
}



void MainWindow::on_pushButton_clicked()//кнопка для выполнения действий
{
    double op1, op2, res; //переменные для операндов и результата
    QString stroka; //строка для преобразования
    bool flag; //признак успешности преобразования

    if (ui->radioButton_Sum->isChecked()) //проверяем выбрана ли радиокнопка сложение
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага


        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            stroka=ui->lineEdit_OP2->text(); //скопировали введенное значение в строку
            op2=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага
            if (flag and !isnan(op2)) //проверка успешности
            {//успешно
                res=op1+op2; //сложение
                ui->label_Res->setNum(res); //формируем сообщение со значением результата
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
                if (!qIsInf(res)) // ошибка на переполнение
                {
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                }
                else
                {
                    ui->label_Error->setText("Ошибка переполнения"); //формируем сообщение об ошибке
                    ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                    ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
                }
            }
            else
            {//не успешно
                ui->label_Error->setText("Ошибка в слагаемом 2"); //формируем сообщение об ошибке
                ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
            }
        }
        else
        {//не успешно
            ui->label_Error->setText("Ошибка в слагаемом 1"); //формируем сообщение об ошибке
            ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
            ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
        }
    }
    if (ui->radioButton_Sub->isChecked()) //проверяем выбрана ли радиокнопка вычитание
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага


        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            stroka=ui->lineEdit_OP2->text(); //скопировали введенное значение в строку
            op2=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага
            if (flag and !isnan(op2)) //проверка успешности
            {//успешно
                res=op1-op2; //вычитание
                ui->label_Res->setNum(res); //формируем сообщение со значением результата
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
                if (!qIsInf(res)) //переполнение
                {
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                }
                else
                {
                    ui->label_Error->setText("Ошибка переполнения"); //формируем сообщение об ошибке
                    ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                    ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
                }
            }
            else
            {//не успешно
                ui->label_Error->setText("Ошибка в вычитаемом"); //формируем сообщение об ошибке
                ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
            }

        }
        else
        {//не успешно
            ui->label_Error->setText("Ошибка в уменьшаемом"); //формируем сообщение об ошибке
            ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
            ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
        }
    }
    if (ui->radioButton_Div->isChecked())
    {   stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага


        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            stroka=ui->lineEdit_OP2->text(); //скопировали введенное значение в строку
            op2=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага
            if (flag and !isnan(op2)) //проверка успешности
            {//успешно
                if (op2>0 or op2<0)
                {
                    res=op1/op2; //деление
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                    if (!qIsInf(res)) //переполнение
                    {
                        ui->label_Res->setNum(res); // формируем сообщение со значением результата
                        ui->label_Res->show(); // отображаем результат
                        ui->label_Error->hide(); // прячем работующую ошибку
                    }
                    else
                    {
                        ui->label_Error->setText("Ошибка  переполнения"); //формируем сообщение об ошибке
                        ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                        ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
                    }
                }
                else
                {
                    ui->label_Error->setText("Невозможно деление на ноль"); //формируем сообщение об ошибке
                    ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                    ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
                }
            }
            else
            {//не успешно
                ui->label_Error->setText("Ошибка в делителе"); //формируем сообщение об ошибке
                ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
            }
        }
        else
        {//не успешно
            ui->label_Error->setText("Ошибка в делимом"); //формируем сообщение об ошибке
            ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
            ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
        }
    }
    if (ui->radioButton_Mul->isChecked())
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага


        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            stroka=ui->lineEdit_OP2->text(); //скопировали введенное значение в строку
            op2=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага
            if (flag and !isnan(op2)) //проверка успешности
            {//успешно
                res=op1*op2; //умножение
                ui->label_Res->setNum(res); // формируем сообщение со значением результата
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
                if (!qIsInf(res)) // ошибка на переполнение
                {
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                }
                else
                {
                    ui->label_Error->setText("Ошибка переполнения"); //формируем сообщение об ошибке
                    ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                    ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
                }
            }
            else
            {//не успешно
                ui->label_Error->setText("Ошибка в множителе"); //формируем сообщение об ошибке
                ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
            }

        }
        else
        {//не успешно
            ui->label_Error->setText("Ошибка в множимом"); //формируем сообщение об ошибке
            ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
            ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
        }
    }

    if (ui->radioButton_Sqrt->isChecked())
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага


        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            if (op1>=0)
            {
                res=sqrt(op1); //извлечение корня
                ui->label_Res->setNum(res); // формируем сообщение со значением результата
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
                if (!qIsInf(res)) //переполнение
                {
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                }
                else
                {
                    ui->label_Error->setText("Ошибка переполнения"); //формируем сообщение об ошибке
                    ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                    ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
                }
            }
            else
            {
                ui->label_Error->setText("Невозможно найти корень отрицательного числа"); //формируем сообщение об ошибке
                ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
            }
        }
        else
        {//не успешно
            ui->label_Error->setText("Ошибка ввода"); //формируем сообщение об ошибке
            ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
            ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
        }
    }

    if (ui->radioButton_Sin->isChecked())
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага


        double ops = op1/(180/M_PI);
        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            res=sin(ops); //нахождение синуса
            ui->label_Res->setNum(res); // формируем сообщение со значением результата
            ui->label_Res->show(); // отображаем результат
            ui->label_Error->hide(); // прячем работующую ошибку
            if (not ((fmod(op1, 180.0) < 0)||(fmod(op1,180.0)>0)))
            {
                ui->label_Res->setNum(0);
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
            }
            else
            {
                if (!qIsInf(res)) //переполнение
                {
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                }
                else
                {
                    ui->label_Error->setText("Ошибка переполнения"); //формируем сообщение об ошибке
                    ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                    ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
                }
            }
        }
        else
        {//не успешно
            ui->label_Error->setText("Ошибка ввода"); //формируем сообщение об ошибке
            ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
            ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
        }
    }

    if (ui->radioButton_Cos->isChecked())
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага


        double ops = op1/(180/M_PI); //перевод в градусы

        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            res=cos(ops); //нахождение косинуса
            ui->label_Res->setNum(res); // формируем сообщение со значением результата
            ui->label_Res->show(); // отображаем результат
            ui->label_Error->hide(); // прячем работующую ошибку
            if ((not ((fmod(op1, 90.0) < 0)||(fmod(op1,90.0)>0))) && ((fmod(op1, 180.0) < 0) || (fmod(op1,180.0)>0)))
            {
                ui->label_Res->setNum(0);
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
            }
            else
            {
                if (!qIsInf(res)) // ошибка на переполнение
                {
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                }
                else
                {
                    ui->label_Error->setText("Ошибка переполнения"); //формируем сообщение об ошибке
                    ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
                    ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
                }
            }
        }
        else
        {//не успешно
            ui->label_Error->setText("Ошибка ввода"); //формируем сообщение об ошибке
            ui->label_Error->setVisible(true); // отображаем сообщение об ошибке
            ui->label_Res->setVisible(false); // прячем сообщение с предыдущим результатом
        }
    }

    if (ui->radioButton_ASin->isChecked())
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага


        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            if (op1>=-1 and op1<=1)
            {
                res=(asin(op1))*(180/M_PI); //нахождение арксинуса
                ui->label_Res->setNum(res); // формируем сообщение со значением результата
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
                if (!qIsInf(res)) // ошибка на переполнение
                {
                    QString grad_txt;
                    QString min_txt;
                    QString sec_txt;
                    double grad;
                    double min;
                    double sec;
                    double sec_mant;
                    min = modf(res, &grad);
                    min = fabs(min)*60;
                    sec = modf(min, &min);
                    sec = fabs(sec)*60;
                    sec_mant = modf(sec, &sec);
                    grad_txt.setNum(grad);
                    min_txt.setNum(min);
                    sec_txt.setNum(sec);
                    ui->label_Res->setText(grad_txt + "°" + " " + min_txt + "'" + " " + sec_txt + "''");
                }
                else
                {
                    QMessageBox::information(this, "Ошибка", "Ошибка переполнения", QMessageBox::Ok);
                    ui->label_Res->clear();
                }
            }
            else
            {
                QMessageBox::information(this, "Ошибка", "Арксинус определен в значении от -1 до 1", QMessageBox::Ok);
                ui->label_Res->clear();
            }
        }
        else
        {//не успешно
            QMessageBox::information(this, "Ошибка", "Ошибка ввода", QMessageBox::Ok);
            ui->label_Res->clear();
        }
    }

    if (ui->radioButton_ACos->isChecked())
    {
        op1=ui->lineEdit_OP1->text().toDouble(); //скопировали введенное значение в строку

        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            if (op1>=-1 and op1<=1)
            {
                res=(acos(op1))*(180/M_PI); //нахождение аркосинус
                if (!qIsInf(res)) // ошибка на переполнение
                {
                    QString grad_txt;
                    QString min_txt;
                    QString sec_txt;
                    double grad;
                    double min;
                    double sec;
                    double sec_mant;
                    min = modf(res, &grad);
                    min = fabs(min)*60;
                    sec = modf(min, &min);
                    sec = fabs(sec)*60;
                    sec_mant = modf(sec, &sec);
                    grad_txt.setNum(grad);
                    min_txt.setNum(min);
                    sec_txt.setNum(sec);
                    ui->label_Res->setText(grad_txt + "°" + " " + min_txt + "'" + " " + sec_txt + "''");
                }
                else
                {
                    QMessageBox::information(this, "Ошибка", "Ошибка переполнения", QMessageBox::Ok);
                    ui->label_Res->clear();
                }
            }
            else
            {
                QMessageBox::information(this, "Ошибка", "Арккосинус определен в значении от -1 до 1", QMessageBox::Ok);
                ui->label_Res->clear();
            }
        }
        else
        {//не успешно
            QMessageBox::information(this, "Ошибка", "Ошибка ввода", QMessageBox::Ok);
            ui->label_Res->clear();
        }
    }
    if (ui->radioButton_Tan->isChecked())
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага

        double ops = op1/(180/M_PI); //перевод в градусы

        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            res=tan(ops); //нахождение косинуса
            ui->label_Res->setNum(res); // формируем сообщение со значением результата
            ui->label_Res->show(); // отображаем результат
            ui->label_Error->hide(); // прячем работующую ошибку
            if ((not ((fmod(op1, 90.0) < 0)||(fmod(op1,90.0)>0))) && ((fmod(op1, 180.0) < 0) || (fmod(op1,180.0)>0)))
            {
                ui->label_Res->setNum(0);
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
            }
            else
            {
                if (!qIsInf(res)) // ошибка на переполнение
                {
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                }
                else
                {
                    QMessageBox::information(this, "Ошибка", "Ошибка переполнения", QMessageBox::Ok);
                    ui->label_Res->clear();
                }
            }
        }
        else
        {//не успешно
            QMessageBox::information(this, "Ошибка", "Ошибка ввода", QMessageBox::Ok);
        }
    }
    if (ui->radioButton_CTan->isChecked())
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага

        double ops = op1/(180/M_PI); //перевод в градусы

        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            double sinus = sin(ops);
            double cosinus = cos(ops);
            res = cosinus/sinus;
            ui->label_Res->setNum(res); // формируем сообщение со значением результата
            ui->label_Res->show(); // отображаем результат
            ui->label_Error->hide(); // прячем работующую ошибку
            if ((not ((fmod(op1, 90.0) < 0)||(fmod(op1,90.0)>0))) && ((fmod(op1, 180.0) < 0) || (fmod(op1,180.0)>0)))
            {
                ui->label_Res->setNum(0);
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
            }
            else
            {
                if (!qIsInf(res)) // ошибка на переполнение
                {
                    ui->label_Res->setNum(res); // формируем сообщение со значением результата
                    ui->label_Res->show(); // отображаем результат
                    ui->label_Error->hide(); // прячем работующую ошибку
                }
                else
                {
                    QMessageBox::information(this, "Ошибка", "Ошибка переполнения", QMessageBox::Ok);
                    ui->label_Res->clear();
                }
            }
        }
        else
        {//не успешно
                  QMessageBox::information(this, "Ошибка", "Ошибка ввода", QMessageBox::Ok);
                  ui->label_Res->clear();
        }

    }
    if (ui->radioButton_Convert->isChecked())
    {
        stroka=ui->lineEdit_OP1->text(); //скопировали введенное значение в строку
        op1=stroka.toDouble(&flag); //преобразуем строку в число с формированием флага

        double ops = op1*(180/M_PI); //перевод в градусы

        if (flag and !isnan(op1)) //проверка успешности
        {//успешно
            ui->label_Res->setNum(ops); // формируем сообщение со значением результата
            ui->label_Res->show(); // отображаем результат
            ui->label_Error->hide(); // прячем работующую ошибку
            if ((not ((fmod(op1, 90.0) < 0)||(fmod(op1,90.0)>0))) && ((fmod(op1, 180.0) < 0) || (fmod(op1,180.0)>0)))
            {
                ui->label_Res->setNum(0);
                ui->label_Measure->show();
                ui->label_Res->show(); // отображаем результат
                ui->label_Error->hide(); // прячем работующую ошибку
            }
            else
            {
                if (!qIsInf(ops)) // ошибка на переполнение
                {
                    QString grad_txt;
                    QString min_txt;
                    QString sec_txt;
                    double grad;
                    double min;
                    double sec;
                    double sec_mant;
                    min = modf(ops, &grad);
                    min = fabs(min)*60;
                    sec = modf(min, &min);
                    sec = fabs(sec)*60;
                    sec_mant = modf(sec, &sec);
                    grad_txt.setNum(grad);
                    min_txt.setNum(min);
                    sec_txt.setNum(sec);
                    ui->label_Res->setText(grad_txt + "°" + " " + min_txt + "'" + " " + sec_txt + "''");
                }
                else
                {
                    QMessageBox::information(this, "Ошибка", "Ошибка переполнения", QMessageBox::Ok);
                    ui->label_Res->clear();
                }
            }
        }
        else
        {//не успешно
            QMessageBox::information(this, "Ошибка", "Ошибка ввода", QMessageBox::Ok);
            ui->label_Res->clear();
        }
    }
    if (ui->radioButton_GeoTask->isChecked())
    {
        bool x_flag, y_flag, paving_flag, angle_flag;
        double x = ui->lineEdit_OP1->text().toDouble(&x_flag);
        double y = ui->lineEdit_OP2->text().toDouble(&y_flag);
        double paving = ui->lineEdit_OP3->text().toDouble(&paving_flag);
        double angle = ui->lineEdit_OP4->text().toDouble(&angle_flag);


    }
}

void MainWindow::on_radioButton_Sub_clicked()//настраиваем интерфейс вычитание
{
    ui->label_OP1->setText("Уменьшаемое");
    ui->label_OP2->setText("Вычитаемое");
    ui->pushButton->setText("Разность");
    ui->label_Res->hide(); // прячем результат
    ui->label_Error->hide(); // прячем работующую ошибку
    ui->lineEdit_OP2->setVisible(true);
    ui->label_OP2->setVisible(true);
    ui->label_Measure->setVisible(false);
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();

}

void MainWindow::on_radioButton_Mul_clicked()//настраиваем интерфейс умножение
{
    ui->label_OP1->setText("Множимое");
    ui->label_OP2->setText("Множитель");
    ui->pushButton->setText("Произведение");
    ui->label_Res->hide(); // прячем результат
    ui->label_Error->hide(); // прячем работующую ошибку
    ui->lineEdit_OP2->setVisible(true);
    ui->label_OP2->setVisible(true);
    ui->label_Measure->setVisible(false);
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();

}

void MainWindow::on_radioButton_Div_clicked()//настраиваем интерфейс деление
{
    ui->label_OP1->setText("Делимое");
    ui->label_OP2->setText("Делитель");
    ui->pushButton->setText("Частное");
    ui->label_Res->hide(); // прячем результат
    ui->label_Error->hide(); // прячем работующую ошибку
    ui->lineEdit_OP2->setVisible(true);
    ui->label_OP2->setVisible(true);
    ui->label_Measure->setVisible(false);
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}


void MainWindow::on_radioButton_Sqrt_clicked()//настраиваем интерфейс квадратный корень
{
    ui->label_OP1->setText("Корень из");
    ui->pushButton->setText("Посчитать");
    ui->label_Res->hide(); // прячем результат
    ui->label_Error->hide(); // прячем работующую ошибку
    ui->label_OP2->hide(); //прячем 2 операнд
    ui->lineEdit_OP2->hide(); //прячем 2 операнд
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}

void MainWindow::on_radioButton_Sin_clicked()//настраиваем интерфейс синус
{
    ui->label_OP1->setText("Угол в градусах");
    ui->pushButton->setText("Посчитать");
    ui->label_Res->hide(); // прячем результат
    ui->label_Error->hide(); // прячем работующую ошибку
    ui->label_OP2->hide(); //прячем 2 операнд
    ui->lineEdit_OP2->hide(); //прячем 2 операнд
    ui->label_Measure->setVisible(false);
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}

void MainWindow::on_radioButton_Cos_clicked()//настраиваем интерфейс косинус
{
    ui->label_OP1->setText("Угол в градусах");
    ui->pushButton->setText("Посчитать");
    ui->label_Res->hide(); // прячем результат
    ui->label_Error->hide(); // прячем работующую ошибку
    ui->label_OP2->hide(); //прячем 2 операнд
    ui->lineEdit_OP2->hide(); //прячем 2 операнд
    ui->label_Measure->setVisible(false);
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}

void MainWindow::on_radioButton_ASin_clicked()//настраиваем интерфейс арксинус
{
    ui->label_OP1->setText("Число");
    ui->pushButton->setText("Посчитать");
    ui->label_Res->hide(); // прячем результат
    ui->label_Error->hide(); // прячем работующую ошибку
    ui->label_OP2->hide(); //прячем 2 операнд
    ui->lineEdit_OP2->hide(); //прячем 2 операнд
    ui->label_Measure->hide();
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}

void MainWindow::on_radioButton_ACos_clicked()//настраиваем интерфейс арккосинус
{
    ui->label_OP1->setText("Число");
    ui->pushButton->setText("Посчитать");
    ui->label_Res->hide(); // прячем результат
    ui->label_Error->hide(); // прячем работующую ошибку
    ui->label_OP2->hide(); //прячем 2 операнд
    ui->lineEdit_OP2->hide(); //прячем 2 операнд
    ui->label_Measure->setVisible(false);
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}

void MainWindow::on_radioButton_Tan_clicked()
{
    ui->label_OP1->setText("Угол в градусах");
    ui->pushButton->setText("Посчитать");
    ui->label_Res->clear();
    ui->label_Error->clear();
    ui->label_OP2->clear();
    ui->lineEdit_OP2->hide();
    ui->label_Measure->hide();
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}

void MainWindow::on_radioButton_CTan_clicked()
{
    ui->label_OP1->setText("Угол в градусах");
    ui->pushButton->setText("Посчитать");
    ui->label_Res->clear();
    ui->label_Error->clear();
    ui->label_OP2->clear();
    ui->lineEdit_OP2->hide();
    ui->label_Measure->hide();
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}

void MainWindow::on_radioButton_Convert_clicked()
{
    ui->label_OP1->setText("Угол в радианах");
    ui->pushButton->setText("Посчитать");
    ui->label_Res->clear();
    ui->label_Error->clear();
    ui->label_OP2->clear();
    ui->lineEdit_OP2->hide();
    ui->label_Measure->hide();
    ui->label_OP3->hide();
    ui->label_OP4->hide();
    ui->lineEdit_OP3->hide();
    ui->lineEdit_OP4->hide();
}



void MainWindow::on_radioButton_GeoTask_clicked()
{
    ui->label_OP1->setText("Положение точки А по X");
    ui->label_OP2->setText("Положение точки B по Y");
    ui->label_OP3->setText("Горизонтальное проложение линии");
    ui->label_OP4->setText("Дирекционный угол");
    ui->label_Res->clear();
    ui->label_Error->clear();
    ui->label_OP3->show();
    ui->label_OP4->show();
}

