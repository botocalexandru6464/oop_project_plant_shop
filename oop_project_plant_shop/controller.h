#pragma once
#include "command.h"
#include <memory>
#include "csvrepo.h"
#include "jsonrepo.h"

class Controller {
private:
    shared_ptr<Repository> repo;
    vector<shared_ptr<Command>> undoStack;
    vector<shared_ptr<Command>> redoStack;

public:
    Controller(shared_ptr<Repository> repo);
    void addPlant(const Plant& plant);
    void removePlant(const string& name);
    void updatePlant(const Plant& plant);
    vector<Plant> filterBySpecies(const string& species) const;
    vector<Plant> getAllPlants() const;
    Plant findPlantByName(const string& name) const;
    void undo();
    void redo();
};