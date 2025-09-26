#include "studydialog.h"
#include "ui_studydialog.h"
#include <QCheckBox>
#include <QMessageBox>
#include <random>
#include <algorithm>
//#include <QDebug>

StudyDialog::StudyDialog(const QMap<QString, QMap<QString, QString>>& wordSets, QWidget *parent) :
    QDialog(parent), ui(new Ui::StudyDialog), wordSets(wordSets)
{
    ui->setupUi(this);

    //qDebug() << "StudyDialog: Available sets:" << wordSets.keys();

    // Настраиваем QTextEdit для красивого отображения слов
    ui->wordTextEdit->setReadOnly(true);
    ui->wordTextEdit->setFrameStyle(QFrame::NoFrame);
    ui->wordTextEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->wordTextEdit->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->wordTextEdit->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);

    // Делаем фон прозрачным, чтобы выглядело как Label
    ui->wordTextEdit->setStyleSheet("background: transparent;");

    QLayoutItem* item;
    while ((item = ui->setsLayout->takeAt(0)) != nullptr) {
        if (item->widget()) {
            delete item->widget();
        }
        delete item;
    }

    for (auto it = wordSets.begin(); it != wordSets.end(); ++it) {
        QCheckBox *checkBox = new QCheckBox(it.key(), this);
        //qDebug() << "Adding checkbox for set:" << it.key();
        ui->setsLayout->addWidget(checkBox);
    }
}

StudyDialog::~StudyDialog()
{
    delete ui;
}

void StudyDialog::on_startButton_clicked()
{
    currentWords.clear();

    //qDebug() << "Starting study session...";

    // Собираем выбранные наборы
    bool hasSelectedSets = false;
    for (int i = 0; i < ui->setsLayout->count(); ++i) {
        QCheckBox *checkBox = qobject_cast<QCheckBox*>(ui->setsLayout->itemAt(i)->widget());

        //if (checkBox) {
            //qDebug() << "Checkbox:" << checkBox->text() << "Checked:" << checkBox->isChecked();
        //}
        if (checkBox && checkBox->isChecked()) {
            QString setName = checkBox->text();

            //qDebug() << "Processing set:" << setName;

            // Проверяем, есть ли такой набор в wordSets
            if (wordSets.contains(setName)) {

                //qDebug() << "Set found, words count:" << wordSets.value(setName).size();

                // Добавляем слова из выбранного набора в currentWords
                QMap<QString, QString> setWords = wordSets.value(setName);
                for (auto it = setWords.begin(); it != setWords.end(); ++it) {
                    currentWords[it.key()] = it.value();
                }
                hasSelectedSets = true;
            } else {
                //qDebug() << "Set not found in wordSets!";
                QMessageBox::warning(this, "Ошибка",
                                     QString("Набор '%1' не найден в сохраненных наборах").arg(setName));
            }
        }
    }

    //qDebug() << "Total words collected:" << currentWords.size();

    if (!hasSelectedSets || currentWords.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите хотя бы один набор");
        return;
    }

    keys = currentWords.keys();

    //qDebug() << "Words to study:" << keys;

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(keys.begin(), keys.end(), g);
    currentIndex = 0;
    correctCount = 0;
    ui->stackedWidget->setCurrentIndex(1);
    showNextWord();
}

void StudyDialog::showNextWord()
{
    if (currentIndex < keys.size()) {
        QString word = keys[currentIndex];
        QString html = QString("<html><body><p align='center' style='font-size: 16pt; font-weight: bold; margin: 10px;'>%1</p></body></html>").arg(word.toHtmlEscaped());
        ui->wordTextEdit->setHtml(html);

        ui->progressLabel->setText(QString("%1/%2").arg(currentIndex + 1).arg(keys.size()));
    } else {
        ui->resultLabel->setText(QString("Правильно: %1 из %2").arg(correctCount).arg(keys.size()));
        ui->stackedWidget->setCurrentIndex(2);
    }
}

void StudyDialog::on_checkButton_clicked()
{
    if (currentIndex >= keys.size()) return;

    QString currentWord = keys[currentIndex];
    QString translation = currentWords[currentWord];

    if (ui->answerEdit->text().compare(translation, Qt::CaseInsensitive) == 0) {
        correctCount++;
        QMessageBox::information(this, "Правильно", "Верный ответ!");
    } else {
        QMessageBox::warning(this, "Неправильно", QString("Правильный ответ: %1").arg(translation));
    }

    currentIndex++;
    ui->answerEdit->clear();
    showNextWord();
}

void StudyDialog::on_closeButton_clicked()
{
    this->accept(); // или this->close();
}
