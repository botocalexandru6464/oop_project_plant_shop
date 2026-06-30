#include "plant.h"

Plant::Plant(const string& name, const string& species, double price, int quantity) {
	this->name = name;
	this->species = species;
	this->price = price;
	this->quantity = quantity;
}

string Plant::getName() const {
	return name;
}

string Plant::getSpecies() const {
	return species;
}

double Plant::getPrice() const {
	return price;
}

int Plant::getQuantity() const {
	return quantity;
}

void Plant::setPrice(double newPrice) {
	this->price = newPrice;
}

void Plant::setQuantity(int newQuantity) {
	this->quantity = newQuantity;
}

bool Plant::operator==(const Plant& other) const {
	return name == other.name;
}