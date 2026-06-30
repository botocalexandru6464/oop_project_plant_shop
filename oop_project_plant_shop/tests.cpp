#include "Tests.h"
#include "csvrepo.h"
#include "jsonrepo.h"
#include "plant.h"
#include "controller.h"
#include <fstream>
#include <cassert>

void testControllerWith(std::shared_ptr<Repository> repo) {
    Controller c(repo);

    // Clear all
    for (const auto& p : c.getAllPlants())
        c.removePlant(p.getName());

    Plant p1("Rose", "Rosaceae", 5.99, 10);
    Plant p2("Tulip", "Liliaceae", 3.50, 5);
    Plant p3("Daisy", "Asteraceae", 2.25, 7);

    c.addPlant(p1);
    c.addPlant(p2);
    c.addPlant(p3);
    assert(c.getAllPlants().size() == 3);

    try {
        c.addPlant(p1);
        assert(false);
    }
    catch (...) {}

    auto lilies = c.filterBySpecies("Liliaceae");
    assert(lilies.size() == 1 && lilies[0].getName() == "Tulip");

    Plant updated = Plant("Tulip", "Liliaceae", 4.25, 9);
    c.updatePlant(updated);
    assert(c.findPlantByName("Tulip").getPrice() == 4.25);

    c.undo();
    assert(c.findPlantByName("Tulip").getPrice() == 3.50);

    c.redo();
    assert(c.findPlantByName("Tulip").getPrice() == 4.25);

    c.removePlant("Daisy");
    assert(c.getAllPlants().size() == 2);

    c.undo();
    assert(c.getAllPlants().size() == 3);
}

void runTests() {
    std::ofstream("test_plants.csv").close();
    std::ofstream("test_plants.json") << "[]";

    auto csvRepo = std::make_shared<CSVRepository>("test_plants.csv");
    auto jsonRepo = std::make_shared<JSONRepository>("test_plants.json");

    testControllerWith(csvRepo);
    testControllerWith(jsonRepo);
}
