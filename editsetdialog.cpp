#include "editsetdialog.h"
#include "ui_editsetdialog.h"
#include "addsetdialog.h"
#include <QMessageBox>

EditSetDialog::EditSetDialog(QMap<QString, QMap<QString, QString>> &wordSets, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::EditSetDialog),
    wordSets(wordSets)
{
    ui->setupUi(this);

    // Заполняем комбобокс названиями наборов
    ui->setComboBox->addItems(wordSets.keys());

    if (wordSets.isEmpty()) {
        ui->confirmButton->setEnabled(false);
    }
}

EditSetDialog::~EditSetDialog()
{
    delete ui;
}

void EditSetDialog::on_setComboBox_currentIndexChanged(int index)
{
    if (index >= 0) {
        ui->confirmButton->setEnabled(true);
    }
}

void EditSetDialog::on_confirmButton_clicked()
{
    QString selectedSet = ui->setComboBox->currentText();

    // Создаем диалог добавления набора, но заполняем его данными выбранного набора
    AddSetDialog dialog;
    dialog.setWindowTitle("Редактирование набора: " + selectedSet);

    // Заполняем диалог данными выбранного набора
    QMap<QString, QString> words = wordSets.value(selectedSet);
    dialog.fillWithData(selectedSet, words, false);

    if (dialog.exec() == QDialog::Accepted) {
        QString newSetName = dialog.getSetName();
        QMap<QString, QString> newWords = dialog.getWords();

        if (!newSetName.isEmpty() && !newWords.isEmpty()) {
            // Удаляем старый набор
            wordSets.remove(selectedSet);
            // Добавляем обновленный
            wordSets.insert(newSetName, newWords);
            QMessageBox::information(this, "Успех", "Набор успешно отредактирован!");
            accept();
        }
    }
}

void EditSetDialog::on_backButton_clicked()
{
    reject();
}
