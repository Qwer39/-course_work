#ifndef DELETESETDIALOG_H
#define DELETESETDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui {
class DeleteSetDialog;
}

class DeleteSetDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DeleteSetDialog(QMap<QString, QMap<QString, QString>> &wordSets, QWidget *parent = nullptr);
    ~DeleteSetDialog();

private slots:
    void on_deleteButton_clicked();
    void on_backButton_clicked();

private:
    Ui::DeleteSetDialog *ui;
    QMap<QString, QMap<QString, QString>> &wordSets;
};

#endif // DELETESETDIALOG_H
