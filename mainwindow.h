#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addSetButton_clicked();
    void on_studyButton_clicked();
    void on_editButton_clicked();

private:
    Ui::MainWindow *ui;
    QMap<QString, QMap<QString, QString>> wordSets; // Наборы слов
    void loadSets();
    void saveSets();
};
#endif // MAINWINDOW_H
