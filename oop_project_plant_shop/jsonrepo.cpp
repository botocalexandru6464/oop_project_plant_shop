#include "jsonrepo.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

JSONRepository::JSONRepository(const QString& filename) : filename(filename) {
    loadFromFile();
}

void JSONRepository::loadFromFile() {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QByteArray data = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    plants.clear();
    for (const auto& value : doc.array()) {
        QJsonObject obj = value.toObject();
        Plant p(
            obj["task"].toString().toStdString(),
            obj["frequency"].toString().toStdString(),
            obj["duration"].toDouble(),
            obj["priority"].toInt()
        );
        plants.push_back(p);
    }
}

void JSONRepository::saveToFile() const {
    QJsonArray array;
    for (const auto& p : plants) {
        QJsonObject obj;
        obj["task"] = QString::fromStdString(p.getName());
        obj["frequency"] = QString::fromStdString(p.getSpecies());
        obj["duration"] = p.getPrice();
        obj["priority"] = p.getQuantity();
        array.append(obj);
    }
    QJsonDocument doc(array);
    QFile file(filename);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        file.write(doc.toJson());
        file.close();
    }
}

void JSONRepository::addPlant(const Plant& plant) {
    plants.push_back(plant);
    saveToFile();
}

void JSONRepository::removePlant(const string& name) {
    auto it = remove_if(plants.begin(), plants.end(), [&](const Plant& p) {
        return p.getName() == name;
        });
    if (it != plants.end()) {
        plants.erase(it, plants.end());
        saveToFile();
    }
}

void JSONRepository::updatePlant(const Plant& plant) {
    for (auto& p : plants) {
        if (p.getName() == plant.getName()) {
            p = plant;
            saveToFile();
            return;
        }
    }
}

vector<Plant> JSONRepository::getAllPlants() const {
    return vector<Plant>(plants.begin(), plants.end());
}

Plant JSONRepository::findByName(const string& name) const {
    for (const auto& plant : plants) {
        if (plant.getName() == name)
            return plant;
    }
    throw runtime_error("Task not found: " + name);
}