#pragma once
#include <string>

using namespace std;

class Plant {
private:
    string name;
    string species;
    double price;
    int quantity;

public:
    Plant(const string& name, const string& species, double price, int quantity);
    string getName() const;
    string getSpecies() const;
    double getPrice() const;
    int getQuantity() const;
    void setPrice(double newPrice);
    void setQuantity(int newQuantity);
    bool operator==(const Plant& other) const;
};