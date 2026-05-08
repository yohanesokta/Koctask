#include "TaskItem.h"
#include <QPushButton>

TaskItem::TaskItem(const QString &time, const QString &description, QWidget *parent)
    : QWidget(parent) {
    setupUi(time, description);
}

void TaskItem::setupUi(const QString &time, const QString &description) {
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(15, 12, 15, 12);
    layout->setSpacing(15);

    QLabel *timeLabel = new QLabel(time, this);
    timeLabel->setStyleSheet("font-weight: bold; color: #555;");
    timeLabel->setFixedWidth(50);

    QLabel *descLabel = new QLabel(description, this);
    descLabel->setWordWrap(true);

    QPushButton *deleteBtn = new QPushButton("×", this);
    deleteBtn->setFixedSize(24, 24);
    deleteBtn->setCursor(Qt::PointingHandCursor);
    deleteBtn->setStyleSheet(
        "QPushButton { border: none; color: #e74c3c; font-size: 18px; font-weight: bold; background: transparent; }"
        "QPushButton:hover { color: #c0392b; background: #fee; border-radius: 12px; }"
    );

    layout->addWidget(timeLabel);
    layout->addWidget(descLabel, 1);
    layout->addWidget(deleteBtn);

    // Modern card-like styling for Android feel
    setStyleSheet(
        "TaskItem { background-color: white; border: 1px solid #e0e0e0; border-radius: 4px; margin: 2px; }"
        "TaskItem:hover { border-color: #bdbdbd; background-color: #fafafa; }"
    );

    connect(deleteBtn, &QPushButton::clicked, this, &TaskItem::deleteRequested);
}
