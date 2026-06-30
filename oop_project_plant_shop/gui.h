#pragma once
#include <QWidget>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include "controller.h"

class MainWindow : public QWidget {
    Q_OBJECT

private:
    Controller& controller;
    QListWidget* plantList;
    QLineEdit* nameEdit;
    QLineEdit* speciesEdit;
    QLineEdit* priceEdit;
    QLineEdit* quantityEdit;
    QLineEdit* filterEdit;
    QPushButton* addButton;
    QPushButton* updateButton;
    QPushButton* deleteButton;
    QPushButton* undoButton;
    QPushButton* redoButton;
    QPushButton* filterButton;
    QPushButton* refreshButton;
    void initUI();
    void connectSignals();
    void refreshList(const std::vector<Plant>& plants);
    void onAdd();
    void onUpdate();
    void onDelete();
    void onUndo();
    void onRedo();
    void onFilter();
    void onRefresh();

public:
    MainWindow(Controller& controller, QWidget* parent = nullptr);
};