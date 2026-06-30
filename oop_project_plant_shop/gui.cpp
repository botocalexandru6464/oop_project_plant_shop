#include "gui.h"
#include <QHBoxLayout>
#include <QMessageBox>
#include <QLabel>

MainWindow::MainWindow(Controller& controller, QWidget* parent)
    : QWidget(parent), controller(controller) {
    initUI();
    connectSignals();
    refreshList(controller.getAllPlants());
}

void MainWindow::initUI() {
    this->setWindowTitle("Task Management App");
    plantList = new QListWidget(this);
    nameEdit = new QLineEdit(this);
    speciesEdit = new QLineEdit(this);
    priceEdit = new QLineEdit(this);
    quantityEdit = new QLineEdit(this);
    filterEdit = new QLineEdit(this);
    addButton = new QPushButton("Add");
    updateButton = new QPushButton("Update");
    deleteButton = new QPushButton("Delete");
    undoButton = new QPushButton("Undo");
    redoButton = new QPushButton("Redo");
    filterButton = new QPushButton("Filter");
    refreshButton = new QPushButton("Refresh");
    auto layout = new QVBoxLayout(this);
    layout->addWidget(plantList);
    layout->addWidget(new QLabel("Task:"));
    layout->addWidget(nameEdit);
    layout->addWidget(new QLabel("Frequency:"));
    layout->addWidget(speciesEdit);
    layout->addWidget(new QLabel("Duration (minutes):"));
    layout->addWidget(priceEdit);
    layout->addWidget(new QLabel("Priority:"));
    layout->addWidget(quantityEdit);
    auto btnLayout = new QHBoxLayout();
    btnLayout->addWidget(addButton);
    btnLayout->addWidget(updateButton);
    btnLayout->addWidget(deleteButton);
    btnLayout->addWidget(undoButton);
    btnLayout->addWidget(redoButton);
    layout->addLayout(btnLayout);
    layout->addWidget(new QLabel("Filter by frequency:"));
    layout->addWidget(filterEdit);
    layout->addWidget(filterButton);
    layout->addWidget(refreshButton);
}

void MainWindow::connectSignals() {
    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(updateButton, &QPushButton::clicked, this, &MainWindow::onUpdate);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::onDelete);
    connect(undoButton, &QPushButton::clicked, this, &MainWindow::onUndo);
    connect(redoButton, &QPushButton::clicked, this, &MainWindow::onRedo);
    connect(filterButton, &QPushButton::clicked, this, &MainWindow::onFilter);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::onRefresh);
}

void MainWindow::refreshList(const vector<Plant>& plants) {
    plantList->clear();
    for (const auto& p : plants) {
        QString text = QString::fromStdString(p.getName()) + " | Freq: " +
                       QString::fromStdString(p.getSpecies()) + " | " +
                       QString::number(p.getPrice(), 'f', 2) + " minutes | Prio: " +
                       QString::number(p.getQuantity());
        plantList->addItem(text);
    }
}

void MainWindow::onAdd() {
    try {
        Plant p(nameEdit->text().toStdString(),
            speciesEdit->text().toStdString(),
            priceEdit->text().toDouble(),
            quantityEdit->text().toInt());
        controller.addPlant(p);
        refreshList(controller.getAllPlants());
    }
    catch (...) {
        QMessageBox::warning(this, "Error", "Task already exists.");
    }
}

void MainWindow::onUpdate() {
    try {
        Plant p(nameEdit->text().toStdString(),
            speciesEdit->text().toStdString(),
            priceEdit->text().toDouble(),
            quantityEdit->text().toInt());
        controller.updatePlant(p);
        refreshList(controller.getAllPlants());
    }
    catch (...) {
        QMessageBox::warning(this, "Error", "Failed to update task.");
    }
}

void MainWindow::onDelete() {
    try {
        controller.removePlant(nameEdit->text().toStdString());
        refreshList(controller.getAllPlants());
    }
    catch (...) {
        QMessageBox::warning(this, "Error", "Failed to delete task.");
    }
}

void MainWindow::onUndo() {
    controller.undo();
    refreshList(controller.getAllPlants());
}

void MainWindow::onRedo() {
    controller.redo();
    refreshList(controller.getAllPlants());
}

void MainWindow::onFilter() {
    auto results = controller.filterBySpecies(filterEdit->text().toStdString());
    refreshList(results);
}

void MainWindow::onRefresh() {
    refreshList(controller.getAllPlants());
}