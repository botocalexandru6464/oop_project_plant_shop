#include "controller.h"
#include <stdexcept>
#include <sstream>

Controller::Controller(shared_ptr<Repository> repo) : repo(move(repo)) {};

void Controller::addPlant(const Plant& plant) {
    for (const auto& p : repo->getAllPlants()) {
        if (p.getName() == plant.getName()) {
            throw runtime_error("A task with this name already exists.");
        }
    }
    repo->addPlant(plant);
    undoStack.push_back(make_shared<AddCommand>(repo.get(), plant));
    redoStack.clear();
}

void Controller::removePlant(const string& name) {
    auto plant = repo->findByName(name);
    repo->removePlant(name);
    undoStack.push_back(std::make_shared<DeleteCommand>(repo.get(), plant));
    redoStack.clear();
}

void Controller::updatePlant(const Plant& newPlant) {
    auto oldPlant = repo->findByName(newPlant.getName());
    repo->updatePlant(newPlant);
    undoStack.push_back(std::make_shared<UpdateCommand>(repo.get(), oldPlant, newPlant));
    redoStack.clear();
}

vector<Plant> Controller::getAllPlants() const {
    return repo->getAllPlants();
}

vector<Plant> Controller::filterBySpecies(const string& species) const {
    vector<Plant> all = repo->getAllPlants();
    vector<Plant> result;
    copy_if(all.begin(), all.end(), back_inserter(result), [&](const Plant& p) {
        return p.getSpecies() == species;
        });
    return result;
}

Plant Controller::findPlantByName(const string& name) const {
    for (const auto& p : repo->getAllPlants()) {
        if (p.getName() == name) return p;
    }
    throw runtime_error("Task not found: " + name);
}

void Controller::undo() {
    if (!undoStack.empty()) {
        auto cmd = undoStack.back();
        cmd->undo();
        undoStack.pop_back();
        redoStack.push_back(cmd);
    }
}

void Controller::redo() {
    if (!redoStack.empty()) {
        auto cmd = redoStack.back();
        cmd->redo();
        redoStack.pop_back();
        undoStack.push_back(cmd);
    }
}