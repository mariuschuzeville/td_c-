#ifndef ENERGY_CARD_H
#define ENERGY_CARD_H

#include "Card.h"

#include <string>

class EnergyCard : public Card {
public:
    explicit EnergyCard(std::string energyType);

    const std::string& getEnergyType() const;
    void displayInfo() const override;

private:
    std::string energyType_;
};

#endif
