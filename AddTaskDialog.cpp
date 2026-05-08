#include "AddTaskDialog.h"

AddTaskDialog::AddTaskDialog(QWidget *parent) : QDialog(parent) {
    setupUi();
}

void AddTaskDialog::setupUi() {
    setWindowTitle("Tambah Tugas Baru");

    QFormLayout *layout = new QFormLayout(this);

    timeEdit = new QTimeEdit(QTime::currentTime(), this);
    descriptionEdit = new QLineEdit(this);
    descriptionEdit->setPlaceholderText("Masukkan deskripsi tugas...");

    layout->addRow("Jam:", timeEdit);
    layout->addRow("Deskripsi:", descriptionEdit);

    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    layout->addRow(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    setMinimumWidth(300);
}

QTime AddTaskDialog::getTime() const {
    return timeEdit->time();
}

QString AddTaskDialog::getDescription() const {
    return descriptionEdit->text();
}
