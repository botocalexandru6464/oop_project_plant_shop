#pragma once
#include "repo.h"

class CSVRepository : public Repository {
private:
    string filename;
    vector<Plant> plants;
    void loadFromFile();
    void saveToFile() const;

public:
    CSVRepository(const string& filename);
    void addPlant(const Plant& plant) override;
    void removePlant(const string& name) override;
    void updatePlant(const Plant& plant) override;
    vector<Plant> getAllPlants() const override;
    Plant findByName(const string& name) const override;
};