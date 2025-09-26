#ifndef EDITDIALOG_H
#define EDITDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui {
class EditDialog;
}

class EditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditDialog(QMap<QString, QMap<QString, QString>> &wordSets, QWidget *parent = nullptr);
    ~EditDialog();

private slots:
    void on_addSetButton_clicked();
    void on_editSetButton_clicked();
    void on_swapButton_clicked();
    void on_deleteButton_clicked();
    void on_backButton_clicked();

private:
    Ui::EditDialog *ui;
    QMap<QString, QMap<QString, QString>> &wordSets;
};

#endif // EDITDIALOG_H
