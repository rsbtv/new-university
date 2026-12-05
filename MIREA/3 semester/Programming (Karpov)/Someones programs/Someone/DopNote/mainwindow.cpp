#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("Безымянный");
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::getFilePath() //взять путь к файлу
{
    return filePath;
}

void MainWindow::setFilePath(QString newFilePath) //установить новый путь к файлу
{
    filePath=newFilePath;
}

void MainWindow::on_action_new_triggered() //новый файл
{
    if (isHaveChanged)
    {
        bool ok=true;
        if (filePath.isEmpty())
        {
            writeFile(ok, true);
        }
        else
        {
            writeFile(ok, false);
        }
        if(!ok)
        {
            return;
        }
    }
    ui->textEdit->clear();
    isHaveChanged=false;
    filePath="";
    this->setWindowTitle("Безымянный");
}

void MainWindow::on_action_open_triggered() //открыть файл
{
    if (isHaveChanged)
    {
        bool ok=true;
        if (filePath=="")
        {
            writeFile(ok, true);
        }
        else
        {
            writeFile(ok, false);
        }

        if(!ok)
        {
            return;
        }
    }
    QString fileChosePath=QFileDialog::getOpenFileName(this,tr("Открыть файл"),"D:\\nnn",tr("Text files (*.txt)"));
    if (fileChosePath!="")
    {
        if (!fileChosePath.endsWith(".txt"))
        {
            //если выбран не txt файл
        }
        filePath=fileChosePath; //сохраняем в глобальную переменную путь к выбранному файлу
        bool ok;
        QString text=readFile(ok);
        if (ok)
        {
            ui->textEdit->setPlainText(text);

            QString fileName;
            fileName=QFileInfo(filePath).fileName();
            this->setWindowTitle(fileName);
            isHaveChanged=false;
        }
    }
    else
    {
        QMessageBox::information(this, "","Файл не выбран");
    }
}

void MainWindow::on_action_save_triggered() //сохранить файл
{
    bool ok;
    if (filePath=="")
    {
        writeFile(ok, true);
    }
    else
    {
        QString text;
        text=ui->textEdit->toPlainText();
        QFile file(filePath);
        bool isOpen=file.open(QIODevice::WriteOnly);
        if (!isOpen)
        {
            QMessageBox::information(this, "", "Не удалось открыть файл");
            ok=false;
            return;
        }

        file.write(text.toUtf8());
        QString fileName=QFileInfo(filePath).fileName();
        isHaveChanged=false;
        this->setWindowTitle(fileName);
        file.close();

    }
}

void MainWindow::on_action_saveas_triggered() //сохранить как
{
    QString text;
    text=ui->textEdit->toPlainText();
    if (text=="")
    {
        QMessageBox::information(this, "", "Поле ввода пустое");
        return;
    }

    QString fileChosePath=QFileDialog::getSaveFileName(this,tr("Сохранить файл"),"D:\\nnn",tr("Text files (*.txt)"));
    if (fileChosePath=="")
    {
        QMessageBox::information(this, "", "Путь не выбран");
        return;
    }
    filePath=fileChosePath; //сохраняем выбранный пользователем путь к файлу

    bool ok;
    writeFile(ok, false); //дополнительно спрашиваем куда сохранить
}

void MainWindow::on_action_exit_triggered() //выход
{
    this->close();
}

bool MainWindow::getIsHaveChanged() const //берем значение перепенной, хранящую наличие изменения в поле ввода
{
    return isHaveChanged;
}

void MainWindow::setIsHaveChanged(bool value) //установка логического выражения в переменную, хранящую информацию о том, были ли произведены изменения в поле ввода
{
    isHaveChanged = value;
}

QString MainWindow::readFile(bool &ok) //функция чтения файла
{
    if (filePath=="")
    {
        QMessageBox::information(this, "", "Файл не выбран");
        ok=false;
        return "";
    }
    if (!QFile::exists(filePath)) //если файл не существует
    {
        QMessageBox::information(this, "", "Файл не существует");
        ok=false;
        return "";
    }
    QFile file;
    file.setFileName(filePath);
    bool isOpen=file.open(QIODevice::ReadOnly);
    if (!isOpen)
    {
        QMessageBox::information(this, "", "Не удалось открыть файл");
        ok=false;
        return "";
    }
    QString text=file.readAll(); //читаем весь файл
    file.close();
    ok=true;
    return text; //возвращаем прочтенный текст

}

void MainWindow::writeFile(bool &ok, /*bool question,*/ bool flagWantSave) //функция записи файла
{
    ok=false;
    QString text;
    text=ui->textEdit->toPlainText();
//    if (text=="")
//    {
//        QMessageBox::information(this, "", "Поле ввода пустое");
//        ok=false;
//        return;
//    }

//    QMessageBox::StandardButton chose = QMessageBox::information(this, "", "Сохранить данный файл?", QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
    if (/*filePath=="" &&*/ flagWantSave /*&& !ok)*/) //если до этого не был выбран путь сохранения, то спрашиваем, куда сохранить
    {
        QMessageBox::StandardButton chose = QMessageBox::information(this, "", "Сохранить данный файл?", QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
        if (chose==QMessageBox::Yes)
        {
            QString fileChosePath=QFileDialog::getSaveFileName(this,tr("Сохранить файл"),"D:\\nnn",tr("Text files (*.txt)"));
            if (fileChosePath=="")
            {
                QMessageBox::information(this, "", "Путь не выбран");
                ok=false;
                return;
            }
            filePath=fileChosePath; //сохраняем выбранный пользователем путь к файлу
            QFile file(filePath);
            bool isOpen=file.open(QIODevice::WriteOnly);
            if (!isOpen)
            {
                QMessageBox::information(this, "", "Не удалось открыть файл");
                ok=false;
                return;
            }

            file.write(text.toUtf8());
            QString fileName=QFileInfo(filePath).fileName();
            isHaveChanged=false;
            this->setWindowTitle(fileName);
            file.close();

        }
        else if (chose==QMessageBox::No)
        {
            ok=true;
            return;
        }
        else if (chose==QMessageBox::Cancel)
        {
            return;
        }
    }
    else
    {
        QMessageBox::StandardButton chose = QMessageBox::information(this, "", "Сохранить данный файл?", QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
        if (chose==QMessageBox::Yes)
        {
            QFile file(filePath);
            bool isOpen=file.open(QIODevice::WriteOnly);
            if (!isOpen)
            {
                QMessageBox::information(this, "", "Не удалось открыть файл");
                ok=false;
                return;
            }

            file.write(text.toUtf8());
            QString fileName=QFileInfo(filePath).fileName();
            isHaveChanged=false;
            this->setWindowTitle(fileName);
            file.close();

        }
        else if (chose==QMessageBox::No)
        {
            ok=true;
            return;
        }
        else if (chose==QMessageBox::Cancel)
        {
            return;
        }
    }

//    if (!QFile::exists(filePath) && question==true) //если файл не существует
//    {
//        QMessageBox::StandardButton chose = QMessageBox::information(this, "", "Перезаписать данный файл?", QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
//        if (chose!=QMessageBox::Yes)
//        {
//            ok=false;
//            return;
//        }
//        ok=true;
//    }

//    QFile file(filePath);
//    bool isOpen=file.open(QIODevice::WriteOnly);
//    if (!isOpen)
//    {
//        QMessageBox::information(this, "", "Не удалось открыть файл");
//        ok=false;
//        return;
//    }

//    file.write(text.toUtf8());
//    QString fileName=QFileInfo(filePath).fileName();
//    isHaveChanged=false;
//    this->setWindowTitle(fileName);
//    file.close();
    ok=true;
}

void MainWindow::on_textEdit_textChanged() //если было изменено содержимое поля ввода
{
    setIsHaveChanged(true);
    QString title=this->windowTitle();
    if (!title.endsWith("*")) //если текущее название не заканчивается на *
    {
        title+="*";
        this->setWindowTitle(title);
    }

}

void MainWindow::closeEvent(QCloseEvent *event) //событие перехвата сигнала выхода
{

    QString text;
    text=ui->textEdit->toPlainText();

    if (isHaveChanged)
    {
        QMessageBox::StandardButton chose = QMessageBox::information(this, "", "Сохранить произведенные изменения?", QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
        if (chose==QMessageBox::Yes)
        {
            //bool ok;
            if (filePath.isEmpty()) //если работаем не в открытом файле
            {
                QString fileChosePath=QFileDialog::getSaveFileName(this,tr("Сохранить файл"),"D:\\nnn",tr("Text files (*.txt)"));
                if (fileChosePath=="")
                {
                    QMessageBox::information(this, "", "Путь не выбран");
                    event->ignore();
                    return;
                }
                filePath=fileChosePath; //сохраняем выбранный пользователем путь к файлу
                QFile file(filePath);
                bool isOpen=file.open(QIODevice::WriteOnly);
                if (!isOpen)
                {
                    QMessageBox::information(this, "", "Не удалось открыть файл");
                    //ok=false;
                    return;
                }

                file.write(text.toUtf8());
                QString fileName=QFileInfo(filePath).fileName();
                isHaveChanged=false;
                this->setWindowTitle(fileName);
                file.close();
            }
            else //если работаем в уже открытом файле
            {

                QFile file(filePath);
                bool isOpen=file.open(QIODevice::WriteOnly);
                if (!isOpen)
                {
                    QMessageBox::information(this, "", "Не удалось открыть файл");
                    //ok=false;
                    return;
                }

                file.write(text.toUtf8());
                QString fileName=QFileInfo(filePath).fileName();
                isHaveChanged=false;
                this->setWindowTitle(fileName);
                file.close();
            }

        }
        else if (chose==QMessageBox::Cancel)
        {
            event->ignore();
        }
        else if (chose==QMessageBox::No)
        {
            event->accept();
        }
    }
}
