#ifndef TASKITEM_H
#define TASKITEM_H

#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>

class TaskItem : public QWidget {
    Q_OBJECT

public:
    TaskItem(const QString &time, const QString &description, QWidget *parent = nullptr);

signals:
    void deleteRequested();

private:
    void setupUi(const QString &time, const QString &description);
};

#endif // TASKITEM_H
