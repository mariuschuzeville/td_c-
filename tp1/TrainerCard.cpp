#include "TrainerCard.h"

#include <iostream>
#include <stdexcept>
#include <utility>

TrainerCard::TrainerCard(std::string cardName, std::string trainerEffect)
    : Card(std::move(cardName)), trainerEffect_(std::move(trainerEffect)) {}

const std::string& TrainerCard::getTrainerEffect() const {
    return trainerEffect_;
}

void TrainerCard::applyEffect(
    const std::vector<PokemonCard*>& actionCards) const {
    if (trainerEffect_ != "heal all your action pokemon" &&
        trainerEffect_ != "heal all your active pokemon") {
        throw std::logic_error("This trainer effect is not supported.");
    }

    for (PokemonCard* pokemon : actionCards) {
        pokemon->heal();
    }
}

void TrainerCard::displayInfo() const {
    std::cout << "Trainer Card - Name: " << getCardName()
              << ", Effect: " << trainerEffect_ << '\n';
}
