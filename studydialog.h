#ifndef STUDYDIALOG_H
#define STUDYDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui {
class StudyDialog;
}

class StudyDialog : public QDialog
{
    Q_OBJECT

public:
    explicit StudyDialog(const QMap<QString, QMap<QString, QString>>& wordSets, QWidget *parent = nullptr);
    ~StudyDialog();

private slots:
    void on_startButton_clicked();
    void on_checkButton_clicked();
    void on_closeButton_clicked();

private:
    Ui::StudyDialog *ui;
    QMap<QString, QMap<QString, QString>> wordSets;
    QMap<QString, QString> currentWords;
    QList<QString> keys;
    int currentIndex;
    int correctCount;
    void showNextWord();
};

#endif // STUDYDIALOG_H
