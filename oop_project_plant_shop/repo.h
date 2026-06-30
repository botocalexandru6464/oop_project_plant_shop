#pragma once
#include "plant.h"
#include <vector>

class Repository {
public:
    virtual void addPlant(const Plant& plant) = 0;
    virtual void removePlant(const string& name) = 0;
    virtual void updatePlant(const Plant& plant) = 0;
    virtual vector<Plant> getAllPlants() const = 0;
    virtual Plant findByName(const string& name) const = 0;
    virtual ~Repository() = default;
};