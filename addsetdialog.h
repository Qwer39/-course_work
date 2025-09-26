#ifndef ADDSETDIALOG_H
#define ADDSETDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui {
class AddSetDialog;
}

class AddSetDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddSetDialog(QWidget *parent = nullptr);
    ~AddSetDialog();
    QMap<QString, QString> getWords() const;
    QString getSetName() const;
    void fillWithData(const QString &setName, const QMap<QString, QString> &words, bool showTable = true);

private slots:
    void on_nextButton_clicked();
    void on_saveButton_clicked();
    void on_backButton_clicked();

private:
    Ui::AddSetDialog *ui;
    QMap<QString, QString> words;
    void parseWords();
    void adjustTableRows();
};

#endif // ADDSETDIALOG_H
