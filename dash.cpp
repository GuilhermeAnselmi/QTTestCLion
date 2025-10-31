#include "dash.h"
#include <QMainWindow>
#include <QVBoxLayout>
#include <QLabel>
#include <QDebug>

Dash::Dash(QWidget *parent) : QMainWindow(parent) {
    // Define window properties
    setWindowTitle("Dashboard");
    setMinimumSize(600, 500);
    setMaximumSize(600, 500);
    setStyleSheet("background-color: gray");
    // showFullScreen();

    // Create Widgets
    _lineEdit = new QLineEdit(this);
    _lineEdit->setStyleSheet("QLineEdit {"
                             "  background-color: darkgray;"
                             "  border: 1px solid black;"
                             "  border-radius: 2px;"
                             "  padding: 5px 5px;"
                             "  color: black;"
                             "} "
                             "QLineEdit:focus {"
                             "  background-color: white;"
                             "  border: 1px solid black;"
                             "  border-radius: 4px;"
                             "}");

    _addButton = new QPushButton("Add", this);
    _addButton->setStyleSheet("QPushButton {"
                              " background-color: gray;"
                              " color: black;"
                              " border: 1px solid black;"
                              " border-radius: 4px;"
                              " padding: 5px 10px"
                              "}"
                              "QPushButton:hover {"
                              " background-color: darkgray;"
                              " color: black;"
                              "}"
                              "QPushButton:pressed {"
                              " background-color: black;"
                              " color: white;"
                              "}");

    _listView = new QListView(this);
    _listView->setStyleSheet("QListView {"
                             "  background-color: lightgray;"
                             "  color: black;"
                             "  border: 1px solid black;"
                             "  border-radius: 5px;"
                             "  padding: 5px;"
                             "  font-size: 11pt;"
                             "}");

    // Create and configure list model
    _listModel = new QStringListModel(this);
    _listModel->setStringList({ "Item 1", "Item 2" });
    _listView->setModel(_listModel);
    _listView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Create layouts
    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputLayout->addWidget(_lineEdit);
    inputLayout->addWidget(_addButton);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addLayout(inputLayout);
    QLabel *title = new QLabel("List Items", this);
    title->setStyleSheet("QLabel {"
                        "   font-size: 12pt;"
                        "   font-weight: bold;"
                        "   color: black;"
                        "   padding: 10px 3px 3px 3px"
                        "}");
    mainLayout->addWidget(title);
    mainLayout->addWidget(_listView);

    // Create central QWidget for hosting layout
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);

    // Define central widget in QMainWindow
    setCentralWidget(centralWidget);

    // Create connect signals
    connect(_addButton, &QPushButton::clicked, this, &Dash::AddItemToList);
    connect(_listView->selectionModel(), &QItemSelectionModel::currentChanged, this, &Dash::DisplaySelectedItem);
}

void Dash::AddItemToList() {
    QString newItem = _lineEdit->text().trimmed();

    if (newItem.isEmpty()) {
        return;
    }

    QStringList currentList = _listModel->stringList();
    currentList.append(newItem);
    _listModel->setStringList(currentList);

    qDebug() << "Added Item: " << newItem;
    _lineEdit->clear();
}

void Dash::DisplaySelectedItem(const QModelIndex &current, const QModelIndex &previous) {
    if (current.isValid()) {
        QString selectedItem = _listModel->data(current, Qt::DisplayRole).toString();
        qDebug() << "Selected Item: " << selectedItem;
    }
}
