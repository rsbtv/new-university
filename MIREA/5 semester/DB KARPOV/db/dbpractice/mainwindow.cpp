#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) // Конструктор
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    db = nullptr;

     // подключение к бд
    if(db != nullptr)
    {
        db->close();
        QMessageBox::information(this, "Ошибка", "База данных не окрыта", QMessageBox::Ok);
    }
    else
    {
        db = new QSqlDatabase(QSqlDatabase::addDatabase("QPSQL"));
        QString dbName("postgres");//наша база данных без расширения
        QString host("127.0.0.1");//адресс сервера
        QString usr("postgres");//логин
        QString pwd("12345678");//пароль
        db->setDatabaseName(dbName);
        db->setHostName(host);
        db->setUserName(usr);
        db->setPassword(pwd);
        db->setPort(5432);
        model = new QSqlRelationalTableModel();
        model->setEditStrategy(QSqlTableModel::OnManualSubmit);
        on_comboBox_currentIndexChanged();
        ui->radioButton->setChecked(true);

        // КАСАЕТСЯ ВХОДА

        // Изменение цвета кнопок
        ui->pushButton_Exit->setStyleSheet("background-color: #005ea5;");
        ui->pushButton_Submit->setStyleSheet("background-color: #005ea5;");
        ui->pushButton_Revert->setStyleSheet("background-color: #005ea5;");
        ui->pushButton_Add->setStyleSheet("background-color: #005ea5;");
        ui->pushButton_Del->setStyleSheet("background-color: #005ea5;");

        // Изменение возможности нажатия
        ui->pushButton_Exit->setEnabled(false);
        ui->pushButton_Add->setEnabled(false);
        ui->pushButton_Del->setEnabled(false);
        ui->pushButton_Submit->setEnabled(false);
        ui->pushButton_Revert->setEnabled(false);
        ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->horizontalSlider->setValue(model->rowCount());
    }

    if (!db->open())
    {
        QMessageBox::warning(this, "Error", db->lastError().text());
        delete db;
        db = nullptr;
    }

}

MainWindow::~MainWindow() // Деструктор
{
    delete ui;
}


void MainWindow::on_pushButton_Submit_clicked() // Сохранить данные
{
    if (model->submitAll())
        QMessageBox::information(this, "Успешно", "Данные сохранены", QMessageBox::Ok);
    else
    {
        QMessageBox::information(this, "Ошибка!", "Данные не сохранены!", QMessageBox::Ok);
        qDebug() << db->lastError().text();
    }
}

void MainWindow::on_pushButton_Revert_clicked() // Отменить изменения
{
    model->revertAll();
}

void MainWindow::on_comboBox_currentIndexChanged()  // Выбор таблицы
{
    ui->comboBox_Search->clear();
    model->setTable("\"" + ui->comboBox->currentText() + "\"");
    switch (ui->comboBox->currentIndex()){
        case 2:
            model->setRelation(model->fieldIndex("genre"), QSqlRelation("\"Жанр\"", "\"id\"", "Жанр"));
        break;
        case 4:
            model->setRelation(model->fieldIndex("playlist_added"), QSqlRelation("\"Плейлист\"", "\"id\"", "\"Название\""));
            model->setRelation(model->fieldIndex("user_id"), QSqlRelation("\"Пользователь\"", "\"id\"", "\"Имя\""));
        break;
        case 5:
            model->setRelation(model->fieldIndex("type"), QSqlRelation("\"Тип плейлиста\"", "\"id\"", "\"Тип\""));
            model->setRelation(model->fieldIndex("creator"), QSqlRelation("\"Пользователь\"", "id", "\"Имя\""));
        break;
        case 6:
            model->setRelation(model->fieldIndex("artist"), QSqlRelation("\"Артист\"", "\"id\"", "\"Имя\""));
            model->setRelation(model->fieldIndex("label"), QSqlRelation("\"Лейбл\"", "\"id\"", "\"Название\""));
        break;
        case 7:
            model->setRelation(model->fieldIndex("album"), QSqlRelation("\"Альбом\"", "\"id\"", "\"Название\""));
            model->setRelation(model->fieldIndex("track"), QSqlRelation("\"Трек\"", "\"id\"", "\"Название\""));
        break;
        case 8:
            model->setRelation(model->fieldIndex("current_label"), QSqlRelation("\"Лейбл\"", "\"id\"", "\"Название\""));
        break;
        case 10:
            model->setRelation(model->fieldIndex("user"), QSqlRelation("\"Пользователь\"", "\"id\"", "\"Имя\""));
            model->setRelation(model->fieldIndex("artist"), QSqlRelation("\"Артист\"", "\"id\"", "\"Имя\""));
        break;
        case 11:
            model->setRelation(model->fieldIndex("playlist"), QSqlRelation("\"Плейлист\"", "\"id\"", "\"Название\""));
            model->setRelation(model->fieldIndex("track"), QSqlRelation("\"Трек\"", "\"id\"", "\"Название\""));
        break;
        default:
            break;
    }
    model->select();
    ui->tableView->setModel(model);
    ui->tableView->setItemDelegate(new QSqlRelationalDelegate(ui->tableView));
    ui->horizontalSlider->setMaximum(model->rowCount());
    model->sort(0, Qt::AscendingOrder);
    ui->horizontalSlider->setValue(model->rowCount());
    ui->tableView->resizeColumnsToContents();

    for (int i = 0; i < model->rowCount(); i++)
        ui->comboBox_Search->addItems(model->headerData(i, Qt::Horizontal).toStringList());
}

void MainWindow::on_pushButton_Add_clicked() // Добавить строку
{
    model->insertRow(model->rowCount());
    ui->horizontalSlider->setMaximum(model->rowCount());
}

void MainWindow::on_pushButton_Del_clicked() // Удалить строку
{
    int selectedRow = ui->tableView->currentIndex().row();

    if (selectedRow >= 0)
        model->removeRow(selectedRow);
    else
        QMessageBox::information(this, "Ошибка!", "Строка не выбрана!", QMessageBox::Ok);
}

void MainWindow::on_horizontalSlider_valueChanged(int value) // Изменили ограничение вывода
{
    ui->label_Slider->setNum(value);
    for (int i = 0; i < model->rowCount(); i++)
        ui->tableView->showRow(i);

    for (int i = ui->label_Slider->text().toInt(); i < model->rowCount(); i++)
        ui->tableView->hideRow(i);
}

void MainWindow::on_pushButton_clicked() // Изменили сортировку
{
    if (ui->radioButton->isChecked())
        model->sort(ui->tableView->currentIndex().column(), Qt::AscendingOrder);
    else
        model->sort(ui->tableView->currentIndex().column(), Qt::DescendingOrder);
}

void MainWindow::on_pushButton_Search_clicked() // Поиск
{
    QString filter;
    int column = ui->comboBox_Search->currentIndex();
    QString columnName = model->headerData(column, Qt::Horizontal).toString();

    if (ui->lineEdit_Search->text().toInt())
        filter = "\"" + columnName + "\" = " + ui->lineEdit_Search->text();
    else
        filter = "\"" + columnName + "\" like '" + ui->lineEdit_Search->text() + "'";

    model->setFilter(filter);
    model->select();

    if (model->rowCount() == 0)
    {
        QMessageBox::information(this, "Ошибка", "Данные не найдены", QMessageBox::Ok);
        model->setFilter("");
        model->select();
    }
}

void MainWindow::on_pushButton_Reset_clicked() // Сброс настроек вывода
{
    on_comboBox_currentIndexChanged();
}

void MainWindow::on_pushButton_Enter_clicked() // Войти как администратор
{
    Dialog_mode dialog;
    dialog.exec();
    if (dialog.getBool() == true)
    {
        admin = true;

        ui->pushButton_Enter->setEnabled(false);
        ui->pushButton_Exit->setEnabled(true);
        ui->pushButton_Add->setEnabled(true);
        ui->pushButton_Del->setEnabled(true);
        ui->pushButton_Submit->setEnabled(true);
        ui->pushButton_Revert->setEnabled(true);

        ui->pushButton_Add->setStyleSheet("background-color: #0078d7");
        ui->pushButton_Del->setStyleSheet("background-color: #0078d7");
        ui->pushButton_Submit->setStyleSheet("background-color: #0078d7");
        ui->pushButton_Revert->setStyleSheet("background-color: #0078d7");
        ui->pushButton_Exit->setStyleSheet("background-color: #0078d7");
        ui->pushButton_Enter->setStyleSheet("background-color: #005ea5;");

        ui->tableView->setEditTriggers(QAbstractItemView::EditTrigger(true));
    }
}

void MainWindow::on_pushButton_Exit_clicked() // Выйти из режима администратора
{
    admin = false;

    ui->pushButton_Enter->setEnabled(true);
    ui->pushButton_Exit->setEnabled(false);
    ui->pushButton_Add->setEnabled(false);
    ui->pushButton_Del->setEnabled(false);
    ui->pushButton_Submit->setEnabled(false);
    ui->pushButton_Revert->setEnabled(false);

    ui->pushButton_Enter->setStyleSheet("background-color: #0078d7");
    ui->pushButton_Exit->setStyleSheet("background-color: #005ea5;");
    ui->pushButton_Submit->setStyleSheet("background-color: #005ea5;");
    ui->pushButton_Revert->setStyleSheet("background-color: #005ea5;");
    ui->pushButton_Add->setStyleSheet("background-color: #005ea5;");
    ui->pushButton_Del->setStyleSheet("background-color: #005ea5;");

    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
}
