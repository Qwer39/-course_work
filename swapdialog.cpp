#include "swapdialog.h"
#include "ui_swapdialog.h"
#include <QListWidgetItem>
#include <QMessageBox>

SwapDialog::SwapDialog(QMap<QString, QMap<QString, QString>> &wordSets, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SwapDialog),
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

SwapDialog::~SwapDialog()
{
    delete ui;
}

void SwapDialog::on_swapButton_clicked()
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
        QMessageBox::warning(this, "Ошибка", "Выберите хотя бы один набор");
        return;
    }

    // Меняем местами слова и переводы в выбранных наборах
    for (int i = 0; i < ui->setsListWidget->count(); ++i) {
        QListWidgetItem *item = ui->setsListWidget->item(i);
        if (item->checkState() == Qt::Checked) {
            QString setName = item->text();
            QMap<QString, QString> originalWords = wordSets.value(setName);
            QMap<QString, QString> swappedWords;

            // Меняем местами ключи и значения
            for (auto it = originalWords.begin(); it != originalWords.end(); ++it) {
                swappedWords[it.value()] = it.key();
            }

            wordSets[setName] = swappedWords;
        }
    }

    QMessageBox::information(this, "Успех", "Слова и переводы успешно поменяны местами!");
    accept();
}

void SwapDialog::on_backButton_clicked()
{
    reject();
}
