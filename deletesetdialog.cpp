#include "deletesetdialog.h"
#include "ui_deletesetdialog.h"
#include <QListWidgetItem>
#include <QMessageBox>

DeleteSetDialog::DeleteSetDialog(QMap<QString, QMap<QString, QString>> &wordSets, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DeleteSetDialog),
    wordSets(wordSets)
{
    ui->setupUi(this);

    // Заполняем список наборов
    for (auto it = wordSets.begin(); it != wordSets.end(); ++it) {
        QListWidgetItem *item = new QListWidgetItem(it.key());
        item->setCheckState(Qt::Unchecked);
        ui->setsListWidget->addItem(item);
    }
}

DeleteSetDialog::~DeleteSetDialog()
{
    delete ui;
}

void DeleteSetDialog::on_deleteButton_clicked()
{
    // Проверяем, что выбран хотя бы один набор
    bool hasSelected = false;
    for (int i = 0; i < ui->setsListWidget->count(); ++i) {
        if (ui->setsListWidget->item(i)->checkState() == Qt::Checked) {
            hasSelected = true;
            break;
        }
    }

    if (!hasSelected) {
        QMessageBox::warning(this, "Ошибка", "Выберите хотя бы один набор для удаления");
        return;
    }

    // Подтверждение удаления
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение удаления",
                                  "Вы уверены, что хотите удалить выбранные наборы?\n"
                                  "Это действие нельзя отменить.",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Удаляем выбранные наборы
        for (int i = ui->setsListWidget->count() - 1; i >= 0; --i) {
            QListWidgetItem *item = ui->setsListWidget->item(i);
            if (item->checkState() == Qt::Checked) {
                QString setName = item->text();
                wordSets.remove(setName);
                delete ui->setsListWidget->takeItem(i);
            }
        }

        QMessageBox::information(this, "Успех", "Наборы успешно удалены!");
        accept();
    }
}

void DeleteSetDialog::on_backButton_clicked()
{
    reject();
}
