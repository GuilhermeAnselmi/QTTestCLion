#ifndef QTTESTCLION_DASH_H
#define QTTESTCLION_DASH_H
#include <QApplication>
#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QListView>
#include <QStringListModel>

class Dash : public QMainWindow {
    Q_OBJECT;

public:
    Dash(QWidget *parent = nullptr);

private slots:
    void AddItemToList();
    void DisplaySelectedItem(const QModelIndex &current, const QModelIndex &previous);

private:
    QLineEdit *_lineEdit;
    QPushButton *_addButton;
    QListView *_listView;
    QStringListModel *_listModel;
};


#endif //QTTESTCLION_DASH_H
