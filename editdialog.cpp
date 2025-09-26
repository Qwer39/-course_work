#include "editdialog.h"
#include "ui_editdialog.h"
#include "addsetdialog.h"
#include "editsetdialog.h"
#include "swapdialog.h"
#include "deletesetdialog.h"
#include <QMessageBox>

EditDialog::EditDialog(QMap<QString, QMap<QString, QString>> &wordSets, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::EditDialog),
    wordSets(wordSets)
{
    ui->setupUi(this);
}

EditDialog::~EditDialog()
{
    delete ui;
}

void EditDialog::on_addSetButton_clicked()
{
    AddSetDialog dialog;
    if (dialog.exec() == QDialog::Accepted) {
        QString setName = dialog.getSetName();
        QMap<QString, QString> words = dialog.getWords();
        if (!setName.isEmpty() && !words.isEmpty()) {
            wordSets.insert(setName, words);
            QMessageBox::information(this, "Успех", "Набор успешно добавлен!");
        }
    }
}

void EditDialog::on_editSetButton_clicked()
{
    if (wordSets.isEmpty()) {
        QMessageBox::information(this, "Информация", "Нет наборов для редактирования");
        return;
    }

    EditSetDialog dialog(wordSets, this);
    dialog.exec();
}

void EditDialog::on_swapButton_clicked()
{
    if (wordSets.isEmpty()) {
        QMessageBox::information(this, "Информация", "Нет наборов для изменения");
        return;
    }

    SwapDialog dialog(wordSets, this);
    dialog.exec();
}

void EditDialog::on_deleteButton_clicked()
{
    if (wordSets.isEmpty()) {
        QMessageBox::information(this, "Информация", "Нет наборов для удаления");
        return;
    }

    DeleteSetDialog dialog(wordSets, this);
    dialog.exec();
}

void EditDialog::on_backButton_clicked()
{
    accept();
}
