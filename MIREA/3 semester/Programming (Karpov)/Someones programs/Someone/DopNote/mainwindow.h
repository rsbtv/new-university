#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFile>
#include <QMessageBox>
#include <QFileDialog>
#include <QCloseEvent>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QString getFilePath();
    void setFilePath(QString newFilePath);

    bool getIsHaveChanged() const;
    void setIsHaveChanged(bool value);

    QString readFile(bool &ok); //считывает текст файла, записанного в filePath
    void writeFile(bool &ok, /*bool question=false,*/ bool flagWantSave=false); //сохранить файл

private slots:
    void on_action_new_triggered();

    void on_action_open_triggered();

    void on_action_save_triggered();

    void on_action_saveas_triggered();

    void on_action_exit_triggered();

    void closeEvent(QCloseEvent *event);

    void on_textEdit_textChanged();

private:
    Ui::MainWindow *ui;

    QString filePath=""; //путь к файлу

    bool isHaveChanged=false; //проверяет, были ли изменения в файле

    //void closeEvent(QCloseEvent *event);
};

#endif // MAINWINDOW_H
