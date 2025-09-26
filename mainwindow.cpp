#include "editdialog.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "addsetdialog.h"
#include "studydialog.h"
#include <QMessageBox>
#include <QSettings>
//#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    loadSets();
}

MainWindow::~MainWindow()
{
    saveSets();
    delete ui;
}

void MainWindow::on_addSetButton_clicked()
{
    AddSetDialog dialog;
    if (dialog.exec() == QDialog::Accepted) {
        QString setName = dialog.getSetName();
        QMap<QString, QString> words = dialog.getWords();

        //qDebug() << "Saving set:" << setName << "with" << words.size() << "words";

        if (setName.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Название набора не может быть пустым");
            return;
        }

        if (words.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Набор должен содержать хотя бы одно слово");
            return;
        }

        wordSets.insert(setName, words);
        saveSets();
        QMessageBox::information(this, "Успех", "Набор успешно сохранен!");
        //qDebug() << "Set saved successfully. Total sets now:" << wordSets.size();
    }
}

void MainWindow::on_studyButton_clicked()
{
    if (wordSets.isEmpty()) {
        QMessageBox::information(this, "Информация", "Сначала добавьте наборы слов для изучения");
        return;
    }

    StudyDialog dialog(wordSets);
    dialog.exec();
}

void MainWindow::on_editButton_clicked()
{
    EditDialog dialog(wordSets, this);
    dialog.exec();
    saveSets();
}

void MainWindow::loadSets()
{
    QSettings settings("MyCompany", "EnglishCards");

    QStringList setNames = settings.value("setNames").toStringList();

    //qDebug() << "Loading sets, count:" << size;

    for (const QString &setName : setNames) {
        QMap<QString, QString> words;

        // Загружаем количество слов в наборе
        int wordCount = settings.value(setName + "/wordCount", 0).toInt();

        // Загружаем каждое слово и перевод
        for (int i = 0; i < wordCount; ++i) {
            QString word = settings.value(setName + "/word" + QString::number(i)).toString();
            QString translation = settings.value(setName + "/translation" + QString::number(i)).toString();

            if (!word.isEmpty() && !translation.isEmpty()) {
                words[word] = translation;
            }
        }

        if (!words.isEmpty()) {
            wordSets[setName] = words;
        }
    }

    qDebug() << "Загружено наборов:" << wordSets.size();
}

void MainWindow::saveSets()
{
    QSettings settings("MyCompany", "EnglishCards");

    QStringList setNames = wordSets.keys();
    settings.setValue("setNames", setNames);

    for (auto it = wordSets.begin(); it != wordSets.end(); ++it) {
        QString setName = it.key();
        QMap<QString, QString> words = it.value();

        settings.setValue(setName + "/wordCount", words.size());

        int index = 0;
        for (auto wordIt = words.begin(); wordIt != words.end(); ++wordIt, ++index) {
            settings.setValue(setName + "/word" + QString::number(index), wordIt.key());
            settings.setValue(setName + "/translation" + QString::number(index), wordIt.value());
        }
    }

    settings.sync();
    qDebug() << "Сохранено наборов:" << wordSets.size();

    //qDebug() << "Saved" << i << "sets total";
}
