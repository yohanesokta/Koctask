#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDate>
#include <QLabel>
#include <QJsonObject>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddButtonClicked();
    void onDateButtonClicked();

private:
    void setupUi();
    void loadTasks();
    void saveTasks();
    void updateTaskList();
    void setApplyButtonEnabled(bool enabled);

    QListWidget *taskList;
    QPushButton *addBtn;
    QPushButton *dateBtn;
    QPushButton *applyBtn;
    QLabel *currentDateLabel;
    QDate currentSelectedDate;

    // In-memory storage for tasks
    QJsonObject allData;
    QJsonObject lastSavedData;
};

#endif // MAINWINDOW_H
