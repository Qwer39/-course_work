#ifndef EDITSETDIALOG_H
#define EDITSETDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui {
class EditSetDialog;
}

class EditSetDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditSetDialog(QMap<QString, QMap<QString, QString>> &wordSets, QWidget *parent = nullptr);
    ~EditSetDialog();

private slots:
    void on_setComboBox_currentIndexChanged(int index);
    void on_confirmButton_clicked();
    void on_backButton_clicked();

private:
    Ui::EditSetDialog *ui;
    QMap<QString, QMap<QString, QString>> &wordSets;
};

#endif // EDITSETDIALOG_H
