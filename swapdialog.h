#ifndef SWAPDIALOG_H
#define SWAPDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui {
class SwapDialog;
}

class SwapDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SwapDialog(QMap<QString, QMap<QString, QString>> &wordSets, QWidget *parent = nullptr);
    ~SwapDialog();

private slots:
    void on_swapButton_clicked();
    void on_backButton_clicked();

private:
    Ui::SwapDialog *ui;
    QMap<QString, QMap<QString, QString>> &wordSets;
};

#endif // SWAPDIALOG_H
