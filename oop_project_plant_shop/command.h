#pragma once
#include "repo.h"

class Command {
public:
    virtual void undo() = 0;
    virtual void redo() = 0;
    virtual ~Command() = default;
};

class AddCommand : public Command {
private:
    Repository* repo;
    Plant plant;
public:
    AddCommand(Repository* repo, const Plant& plant) : repo(repo), plant(plant) {}
    void undo() override {
        repo->removePlant(plant.getName());
    }
    void redo() override {
        repo->addPlant(plant);
    }
};

class DeleteCommand : public Command {
private:
    Repository* repo;
    Plant plant;
public:
    DeleteCommand(Repository* repo, const Plant& plant) : repo(repo), plant(plant) {}
    void undo() override {
        repo->addPlant(plant);
    }
    void redo() override {
        repo->removePlant(plant.getName());
    }
};

class UpdateCommand : public Command {
private:
    Repository* repo;
    Plant oldPlant;
    Plant newPlant;
public:
    UpdateCommand(Repository* repo, const Plant& oldPlant, const Plant& newPlant)
        : repo(repo), oldPlant(oldPlant), newPlant(newPlant) {
    }
    void undo() override {
        repo->updatePlant(oldPlant);
    }
    void redo() override {
        repo->updatePlant(newPlant);
    }
};

/*#pragma once
#include "repo.h"

class Command {
public:
    virtual void undo() = 0;
    virtual void redo() = 0;
    virtual ~Command() = default;
};

class AddCommand : public Command {
private:
    Repository* repo;
    Plant plant;
public:
    AddCommand(Repository* repo, const Plant& plant) : repo(repo), plant(plant) {}
    void undo() override {
        repo->removePlant(plant.getName());
    }
    void redo() override {
        repo->addPlant(plant);
    }
};

class DeleteCommand : public Command {
private:
    Repository* repo;
    Plant plant;
public:
    DeleteCommand(Repository* repo, const Plant& plant) : repo(repo), plant(plant) {}
    void undo() override {
        repo->addPlant(plant);
    }
    void redo() override {
        repo->removePlant(plant.getName());
    }
};

class UpdateCommand : public Command {
private:
    Repository* repo;
    Plant oldPlant;
    Plant newPlant;
public:
    UpdateCommand(Repository* repo, const Plant& oldPlant, const Plant& newPlant)
        : repo(repo), oldPlant(oldPlant), newPlant(newPlant) {
    }
    void undo() override {
        repo->updatePlant(oldPlant);
    }
    void redo() override {
        repo->updatePlant(newPlant);
    }
};*/