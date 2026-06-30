#include "csvrepo.h"
#include <fstream>
#include <sstream>

CSVRepository::CSVRepository(const string& filename) : filename(filename) {
    loadFromFile();
}

void CSVRepository::loadFromFile() {
    ifstream fin(filename);
    plants.clear();
    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string name, species, priceStr, quantityStr;
        getline(ss, name, ',');
        getline(ss, species, ',');
        getline(ss, priceStr, ',');
        getline(ss, quantityStr, ',');
        Plant p(name, species, stod(priceStr), stoi(quantityStr));
        plants.push_back(p);
    }
    fin.close();
}

void CSVRepository::saveToFile() const {
    ofstream fout(filename);
    for (const auto& p : plants) {
        fout << p.getName() << ","
            << p.getSpecies() << ","
            << p.getPrice() << ","
            << p.getQuantity() << "\n";
    }
    fout.close();
}

void CSVRepository::addPlant(const Plant& plant) {
	plants.push_back(plant);
    saveToFile();
}

void CSVRepository::removePlant(const string& name) {
    auto it = remove_if(plants.begin(), plants.end(), [&](const Plant& p) {
        return p.getName() == name;
        });
    if (it != plants.end()) {
        plants.erase(it, plants.end());
        saveToFile();
    }
}

void CSVRepository::updatePlant(const Plant& plant) {
    for (auto& p : plants) {
        if (p.getName() == plant.getName()) {
            p = plant;
            saveToFile();
            return;
        }
    }
}

vector<Plant> CSVRepository::getAllPlants() const {
	return plants;
}

Plant CSVRepository::findByName(const string& name) const {
    for (const auto& plant : plants) {
        if (plant.getName() == name)
            return plant;
    }
    throw runtime_error("Task not found: " + name);
}