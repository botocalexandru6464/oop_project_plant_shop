#pragma once
#include "repo.h"
#include <qstring.h>
#include <qlist.h>

class JSONRepository : public Repository {
private:
    QString filename;
    QList<Plant> plants;
    void loadFromFile();
    void saveToFile() const;

public:
    JSONRepository(const QString& filename);
    void addPlant(const Plant& plant) override;
    void removePlant(const string& name) override;
    void updatePlant(const Plant& plant) override;
    vector<Plant> getAllPlants() const override;
    Plant findByName(const string& name) const override;
};