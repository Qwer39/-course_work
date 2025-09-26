#include "addsetdialog.h"
#include "ui_addsetdialog.h"
#include <QMessageBox>
#include <QStringList>

AddSetDialog::AddSetDialog(QWidget *parent) :
    QDialog(parent), ui(new Ui::AddSetDialog)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);

    // Настраиваем таблицу как только для чтения
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);

    // Устанавливаем заголовки таблицы
    QStringList headers;
    headers << "Слово" << "Перевод";
    ui->tableWidget->setHorizontalHeaderLabels(headers);

    // Включаем перенос текста в ячейках
    ui->tableWidget->setWordWrap(true);
    ui->tableWidget->setTextElideMode(Qt::ElideNone);

    // Настраиваем высоту строк по содержимому
    ui->tableWidget->resizeRowsToContents();

    // Настраиваем заголовки столбцов
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);

    // Устанавливаем минимальную ширину столбцов
    ui->tableWidget->setColumnWidth(0, 200);
    ui->tableWidget->setColumnWidth(1, 200);
}

void AddSetDialog::adjustTableRows()
{
    ui->tableWidget->resizeRowsToContents();
    ui->tableWidget->resizeColumnsToContents();

    for (int col = 0; col < ui->tableWidget->columnCount(); ++col) {
        int width = ui->tableWidget->columnWidth(col);
        if (width < 150) {
            ui->tableWidget->setColumnWidth(col, 150);
        }
        if (width > 300) {
            ui->tableWidget->setColumnWidth(col, 300);
        }
    }
}

AddSetDialog::~AddSetDialog()
{
    delete ui;
}

void AddSetDialog::fillWithData(const QString &setName, const QMap<QString, QString> &words, bool showTable)
{
    // Заполняем первую страницу данными
    this->words = words;

    // Формируем текст для текстового поля
    QString text;
    for (auto it = words.begin(); it != words.end(); ++it) {
        text += it.key() + " - " + it.value() + "\n";
    }
    ui->wordsTextEdit->setPlainText(text);

    // Устанавливаем название набора
    ui->setNameEdit->setText(setName);

    // Если нужно показать таблицу сразу, заполняем ее
    if (showTable) {
        ui->tableWidget->setRowCount(words.size());
        int row = 0;
        for (auto it = words.begin(); it != words.end(); ++it) {
            QTableWidgetItem *wordItem = new QTableWidgetItem(it.key());
            QTableWidgetItem *translationItem = new QTableWidgetItem(it.value());

            wordItem->setFlags(wordItem->flags() & ~Qt::ItemIsEditable);
            translationItem->setFlags(translationItem->flags() & ~Qt::ItemIsEditable);
            wordItem->setTextAlignment(Qt::AlignLeft | Qt::AlignTop);
            translationItem->setTextAlignment(Qt::AlignLeft | Qt::AlignTop);

            ui->tableWidget->setItem(row, 0, wordItem);
            ui->tableWidget->setItem(row, 1, translationItem);
            row++;
        }
        adjustTableRows();
        ui->stackedWidget->setCurrentIndex(1); // Переходим на страницу с таблицей
    } else {
        ui->stackedWidget->setCurrentIndex(0); // Остаемся на странице ввода
    }
}

void AddSetDialog::on_nextButton_clicked()
{
    parseWords();

    if (words.isEmpty()) {
        QMessageBox::warning(this, "Ошибка",
                             "Не удалось распознать слова.\n\n"
                             "Проверьте:\n"
                             "1. Правильность разделителя\n"
                             "2. Формат: слово[разделитель]перевод\n"
                             "3. Что каждая пара слов на новой строке\n"
                             "4. Что слова не пустые");
        return;
    }

    ui->tableWidget->setRowCount(words.size());
    int row = 0;
    for (auto it = words.begin(); it != words.end(); ++it) {
        QTableWidgetItem *wordItem = new QTableWidgetItem(it.key());
        QTableWidgetItem *translationItem = new QTableWidgetItem(it.value());

        wordItem->setFlags(wordItem->flags() & ~Qt::ItemIsEditable);
        translationItem->setFlags(translationItem->flags() & ~Qt::ItemIsEditable);
        wordItem->setTextAlignment(Qt::AlignLeft | Qt::AlignTop);
        translationItem->setTextAlignment(Qt::AlignLeft | Qt::AlignTop);

        ui->tableWidget->setItem(row, 0, wordItem);
        ui->tableWidget->setItem(row, 1, translationItem);
        row++;
    }
    adjustTableRows();

    ui->stackedWidget->setCurrentIndex(1);
}

void AddSetDialog::on_saveButton_clicked()
{
    if (ui->setNameEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите название набора");
        return;
    }
    accept();
}

void AddSetDialog::on_backButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void AddSetDialog::parseWords()
{
    words.clear();
    QString text = ui->wordsTextEdit->toPlainText();
    QString separator = ui->separatorEdit->text();

    if (separator.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите разделитель");
        return;
    }

    QStringList lines = text.split("\n", Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        QStringList parts = line.split(separator);
        if (parts.size() >= 2) {
            QString word = parts[0].trimmed();
            QString translation = parts[1].trimmed();
            if (!word.isEmpty() && !translation.isEmpty()) {
                words[word] = translation;
            }
        }
    }
}

QMap<QString, QString> AddSetDialog::getWords() const
{
    return words;
}

QString AddSetDialog::getSetName() const
{
    return ui->setNameEdit->text();
}
