#ifndef ADDTASKDIALOG_H
#define ADDTASKDIALOG_H

#include <QDialog>
#include <QTimeEdit>
#include <QLineEdit>
#include <QFormLayout>
#include <QDialogButtonBox>

class AddTaskDialog : public QDialog {
    Q_OBJECT

public:
    AddTaskDialog(QWidget *parent = nullptr);

    QTime getTime() const;
    QString getDescription() const;

private:
    void setupUi();

    QTimeEdit *timeEdit;
    QLineEdit *descriptionEdit;
    QDialogButtonBox *buttonBox;
};

#endif // ADDTASKDIALOG_H
