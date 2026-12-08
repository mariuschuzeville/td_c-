#include "EnergyCard.h"

#include <iostream>
#include <utility>

EnergyCard::EnergyCard(std::string energyType)
    : Card("Energy"), energyType_(std::move(energyType)) {}

const std::string& EnergyCard::getEnergyType() const {
    return energyType_;
}

void EnergyCard::displayInfo() const {
    std::cout << "Energy Card - Name: " << getCardName()
              << ", Type: " << energyType_ << '\n';
}
