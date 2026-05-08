#include "MainWindow.h"
#include "AddTaskDialog.h"
#include "TaskItem.h"
#include <QCalendarWidget>
#include <QDialog>
#include <QListWidgetItem>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), currentSelectedDate(QDate::currentDate()) {
    setupUi();
    loadTasks();
    updateTaskList();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUi() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(10);

    QHBoxLayout *headerLayout = new QHBoxLayout();

    currentDateLabel = new QLabel(currentSelectedDate.toString("d/M/yyyy"), this);
    currentDateLabel->setStyleSheet("font-weight: bold; font-size: 16px;");

    dateBtn = new QPushButton("Pilih Tanggal", this);
    addBtn = new QPushButton("+ Tambah Tugas", this);
    applyBtn = new QPushButton("Apply", this);

    setApplyButtonEnabled(false);

    headerLayout->addWidget(currentDateLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(dateBtn);
    headerLayout->addWidget(addBtn);
    headerLayout->addWidget(applyBtn);

    taskList = new QListWidget(this);
    taskList->setFocusPolicy(Qt::NoFocus);
    taskList->setSelectionMode(QAbstractItemView::NoSelection);
    taskList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    taskList->setSpacing(8);
    taskList->setStyleSheet("QListWidget { border: none; background: transparent; }");

    mainLayout->addLayout(headerLayout);
    mainLayout->addWidget(taskList);

    setWindowTitle("My To-Do List");
    resize(500, 500);

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddButtonClicked);
    connect(dateBtn, &QPushButton::clicked, this, &MainWindow::onDateButtonClicked);
    connect(applyBtn, &QPushButton::clicked, this, &MainWindow::saveTasks);
}

void MainWindow::setApplyButtonEnabled(bool enabled) {
    applyBtn->setEnabled(enabled);
    if (enabled) {
        applyBtn->setStyleSheet("font-weight: bold; color: white; background-color: #27ae60; padding: 5px 15px; border-radius: 4px;");
    } else {
        applyBtn->setStyleSheet("font-weight: bold; color: #7f8c8d; background-color: #bdc3c7; padding: 5px 15px; border-radius: 4px;");
    }
}

QString MainWindow::getFilePath() const {
    QString path = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + "/task";
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return path + "/task.json";
}

void MainWindow::loadTasks() {
    QFile file(getFilePath());
    if (file.exists()) {
        if (file.open(QIODevice::ReadOnly)) {
            lastSavedData = QJsonDocument::fromJson(file.readAll()).object();
            allData = lastSavedData;
            file.close();
        }
    } else {
        if (file.open(QIODevice::WriteOnly)) {
            file.write("{}");
            file.close();
        }
        allData = QJsonObject();
        lastSavedData = allData;
    }
    setApplyButtonEnabled(false);
}

void MainWindow::saveTasks() {
    QFile file(getFilePath());
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(allData).toJson());
        file.close();
        lastSavedData = allData;
        setApplyButtonEnabled(false);
    }
}

void MainWindow::updateTaskList() {
    taskList->clear();

    QString dateKey = currentSelectedDate.toString("d/M/yyyy");

    if (allData.contains(dateKey) && allData[dateKey].isObject()) {
        QJsonObject tasks = allData[dateKey].toObject();
        QStringList times = tasks.keys();
        times.sort();

        for (const QString &time : times) {
            QString desc = tasks[time].toString();
            QListWidgetItem *item = new QListWidgetItem(taskList);
            TaskItem *taskWidget = new TaskItem(time, desc);

            connect(taskWidget, &TaskItem::deleteRequested, [this, time](){
                QString dateKey = currentSelectedDate.toString("d/M/yyyy");
                QJsonObject dateTasks = allData[dateKey].toObject();
                dateTasks.remove(time);

                if (dateTasks.isEmpty()) {
                    allData.remove(dateKey);
                } else {
                    allData.insert(dateKey, dateTasks);
                }
                setApplyButtonEnabled(allData != lastSavedData);
                updateTaskList();
            });

            item->setSizeHint(taskWidget->sizeHint());
            taskList->addItem(item);
            taskList->setItemWidget(item, taskWidget);
        }
    }
}

void MainWindow::onAddButtonClicked() {
    AddTaskDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString timeStr = dialog.getTime().toString("HH:mm");
        QString desc = dialog.getDescription();

        QString dateKey = currentSelectedDate.toString("d/M/yyyy");
        QJsonObject dateTasks = allData[dateKey].toObject();
        dateTasks.insert(timeStr, desc);
        allData.insert(dateKey, dateTasks);

        setApplyButtonEnabled(allData != lastSavedData);
        updateTaskList();
    }
}

void MainWindow::onDateButtonClicked() {
    QDialog *dateDialog = new QDialog(this);
    dateDialog->setWindowTitle("Pilih Tanggal");
    QVBoxLayout *layout = new QVBoxLayout(dateDialog);
    QCalendarWidget *calendar = new QCalendarWidget(dateDialog);
    calendar->setSelectedDate(currentSelectedDate);
    layout->addWidget(calendar);

    connect(calendar, &QCalendarWidget::activated, [this, calendar, dateDialog](const QDate &date){
        currentSelectedDate = date;
        currentDateLabel->setText(currentSelectedDate.toString("d/M/yyyy"));
        updateTaskList();
        dateDialog->accept();
    });

    dateDialog->exec();
}
