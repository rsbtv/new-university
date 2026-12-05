#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) // конструктор
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("3a4et");
    ui->spinBox_Row->setMaximum(MAX_MAS_SIZE);
    arr = nullptr;
    no_auto_change=true;

}

MainWindow::~MainWindow() // деструктор
{
    if(arr != nullptr)
        delete [] arr;
    delete ui;
}

void MainWindow::on_pushButton_DoSome_clicked() // слот алгоритма умножения
{
    no_auto_change = false;
    int tableSize{ui->tableWidget->rowCount()};
    double res = 1; // хранит результат умножения
    bool fl, ok{checkTable()}; // признаки успешности
    if(!ok)
    {
        QMessageBox::warning(this, "Ошибка", "Таблица содержит ячейки с некорректными значениямим.", QMessageBox::Ok);
        no_auto_change = true;
        return;
    }

    try
    {
        arr = new int[tableSize]; // выделяем память на хипе
    }
    catch(std::bad_alloc const& e)
    {
        QString str{e.what()};
        QMessageBox::warning(this, "Ошибка", "Память не выделена: " + str, QMessageBox::Ok);//формируем ошибку
        no_auto_change = true;
        return;
    }

    for(int i = 0; i < tableSize; ++i)
        i[arr] = ui->tableWidget->item(i, 0)->text().toInt();

    try
    {
        res = multiply(arr, arr + tableSize, &fl);
    }
    catch(std::overflow_error const& e)
    {
        QString str{e.what()};
        ui->textEdit_res->clear();
        QMessageBox::warning(this, "Внимание!" , "Ошибка: " + str);
        no_auto_change = true;
        delete [] arr;//освобождаем указатели
        arr = nullptr;
        return;
    }
    if(!fl)
    {
        QMessageBox::warning(this, "Внимание!" , "Ошибка, в таблице нет значений удовлетворяющих критериям");
        no_auto_change = true;
        delete [] arr;//освобождаем указатели
        arr = nullptr;
        return;
    }
    ui->textEdit_res->setText(QString::number(res, 'l', 0));

    delete [] arr;//освобождаем указатели
    arr = nullptr;
    no_auto_change = true;
}
double MainWindow::multiply(int* begin, int* end, bool* ok) // функция умножения (Возвращает в ok false, если что-то пошло не так. Бросает исключение переполнения, если таковое возникло)
{
    *ok = false;
    double mul = 1;

    for (int* it = begin; it != end; ++it)
    {
        if((*it) > 0)
        {
            mul *= static_cast<double>((*it));
            *ok = true;
        }
    }
    if(std::isinf(mul))
    {
        *ok = false;
        throw std::overflow_error("переполнение");
        return -1;
    }
    return mul;
}

int MainWindow::linearSearch(int arr[], int N, int x) // линейный поиск
{
    int i;
    for (i = 0; i < N; i++)
        if (arr[i] == x)
            return i;
    return -1;
}

void MainWindow::on_pushButton_Search_clicked() // поиск редчайшего эл.
{
    no_auto_change = false;
    int tableSize{ui->tableWidget->rowCount()};
    bool ok{checkTable()}; // признаки успешности
    if(!ok)
    {
        QMessageBox::warning(this, "Ошибка", "Таблица содержит ячейки с некорректными значениямим.", QMessageBox::Ok);
        no_auto_change = true;
        return;
    }
    try
    {
        arr = new int[tableSize]; // выделяем память на хипе
    }
    catch(std::bad_alloc const& e)
    {
        QString str{e.what()};
        QMessageBox::warning(this, "Ошибка", "Память не выделена: " + str, QMessageBox::Ok);//формируем ошибку
        no_auto_change = true;
        return;
    }
    for (int i = 0; i < tableSize; ++i)
        i[arr] = ui->tableWidget->item(i, 0)->text().toInt();

    //quickSort(arr, 0, tableSize);

    int res{leastFrequent(arr, tableSize)};
    ui->textEdit_res->setText(QString::number(res));

    ui->tableWidget->scrollToItem(ui->tableWidget->item(linearSearch(arr, tableSize, res), 0));


    delete [] arr;//освобождаем указатели
    arr = nullptr;
    no_auto_change = true;
}

void MainWindow::on_spinBox_Row_valueChanged(int arg1) // слот обработки кол-ва строк в тб.
{
    ui->tableWidget->setRowCount(arg1);
    ui->textEdit_res->clear();
}


void MainWindow::on_pushButton_Random_clicked() // слот заполнения тб. случ. значениями
{
    no_auto_change=false;
    int row = ui->tableWidget->rowCount();
    int ran;
    for(int i = 0; i<row; i++)
    {
        ran = rand()%201-100;
        if (ui->tableWidget->item(i,0) == nullptr)
        {
            QTableWidgetItem *ti;//Создал указатель
            ti= new QTableWidgetItem;//Выделил память
            ui->tableWidget->setItem(i,0,ti);//Поместил в таблицу
        }
        ui->tableWidget->item(i,0)->setBackground(Qt::white);
        ui->tableWidget->item(i,0)->setText(QString::number(ran));

    }
    no_auto_change=true;
}

void MainWindow::on_tableWidget_cellChanged(int row, int column)// слот обработки изменения значений в таблице
{
    if(no_auto_change)
    {
        bool ok;
        ui->tableWidget->item(row, column)->text().toInt(&ok);
        if(ok)
        {
            ui->tableWidget->item(row, column)->setBackground(Qt::white);
        }
        else
        {
            ui->tableWidget->item(row, column)->setBackground(Qt::red);
        }
        ui->textEdit_res->clear();
    }
}

bool MainWindow::checkTable() // функция проверки тб. (сам очень старая и несуразная, зато рабочая)
{
    no_auto_change=false;
    bool ok;

    int row = ui->tableWidget->rowCount();
    bool is1err=true;
    bool gl_ok=true;
    int chest = 0;

    for(int i =0; i < row; i++)
    {
        if(ui->tableWidget->item(i, 0) == nullptr)
        {
            gl_ok=false;
            QTableWidgetItem * ti;//Создал указатель
            ti = new QTableWidgetItem;//Выделил память
            ui->tableWidget->setItem(i,0,ti);//Поместил в таблицу
            ui->tableWidget->item(i, 0)->setBackground(Qt::red);
            if(is1err)
            {
                is1err=false;
                chest=i;
            }
        }
        else
        {
            ui->tableWidget->item(i,0)->text().toInt(&ok);
            if(ok)
            {
                ui->tableWidget->item(i,0)->setBackground(Qt::white);
            }
            else
            {
                gl_ok=false;
                ui->tableWidget->item(i,0)->setBackground(Qt::red);
                if(is1err)
                {
                    chest=i;
                    is1err=false;
                }
            }
        }
    }
    if(!gl_ok)
    {
        ui->tableWidget->scrollToItem(ui->tableWidget->item(chest,0));//скролим к первой ошибке
        //QMessageBox::warning(this, "Ошибка", "Таблица содержит ячейки с некорректными значениямим.", QMessageBox::Ok);
        return false;
    }
    no_auto_change=true;
    return true;
}

void MainWindow::quickSort(int *array, int low, int high) // сортировка Хоара
{
    int i = low;
    int j = high;
    int pivot = array[(i + j) / 2];
    int temp;

    while (i <= j)
    {
        while (array[i] < pivot)
            i++;
        while (array[j] > pivot)
            j--;
        if (i <= j)
        {
            temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }
    if (j > low)
        quickSort(array, low, j);
    if (i < high)
        quickSort(array, i, high);
}



void MainWindow::on_pushButton_sort_clicked() // сортировка
{
    no_auto_change = false;
    int tableSize{ui->tableWidget->rowCount()};
    bool ok{checkTable()}; // признаки успешности
    if(!ok)
    {
        QMessageBox::warning(this, "Ошибка", "Таблица содержит ячейки с некорректными значениямим.", QMessageBox::Ok);
        no_auto_change = true;
        return;
    }
    try
    {
        arr = new int[tableSize]; // выделяем память на хипе
    }
    catch(std::bad_alloc const& e)
    {
        QString str{e.what()};
        QMessageBox::warning(this, "Ошибка", "Память не выделена: " + str, QMessageBox::Ok);//формируем ошибку
        no_auto_change = true;
        return;
    }
    for (int i = 0; i < tableSize; ++i)
        i[arr] = ui->tableWidget->item(i, 0)->text().toInt();

    quickSort(arr, 0, tableSize);

    for (int i = 0; i < tableSize; ++i)
    {
        ui->tableWidget->item(i, 0)->setText(QString::number(i[arr]));
    }
    delete [] arr;
    arr = nullptr;
    no_auto_change = true;
}

int MainWindow::leastFrequent(int* arr, int n) // поиск самого редкого элемента в массиве
{
    // Пихаем все в хэш
    std::unordered_map<int, int> hash;
    for (int i = 0; i < n; i++)
        hash[arr[i]]++;

    // ищем редчайший
    int min_count = n+1, res = -1;
    for (auto i : hash) {
        if (min_count >= i.second)
        {
            res = i.first;
            min_count = i.second;
        }
    }
    return res;
}


void MainWindow::on_pushButton_Often_clicked()
{
    no_auto_change = false;
    int tableSize{ui->tableWidget->rowCount()};
    bool ok{checkTable()}; // признаки успешности
    if(!ok)
    {
        QMessageBox::warning(this, "Ошибка", "Таблица содержит ячейки с некорректными значениямим.", QMessageBox::Ok);
        no_auto_change = true;
        return;
    }

    arr = new int[tableSize];
    for (int i = 0; i < tableSize; ++i)
        arr[i] = ui->tableWidget->item(i, 0)->text().toInt();

    finder obj;
    int* value = obj.find(arr, tableSize);


    ui->textEdit_res->clear();
    ui->textEdit_res->setText(QString::number(*value));

    delete [] arr;
    arr = nullptr;

    no_auto_change = true;
}

