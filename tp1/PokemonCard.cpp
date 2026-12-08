#include "PokemonCard.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

PokemonCard::PokemonCard(std::string cardName,std::string pokemonType,std::string familyName,int evolutionLevel,int maxHP,int firstAttackCost,std::string firstAttackDescription,int firstAttackDamage,int secondAttackCost,std::string secondAttackDescription,int secondAttackDamage)
    : Card(std::move(cardName)),
      pokemonType_(std::move(pokemonType)),
      familyName_(std::move(familyName)),
      evolutionLevel_(evolutionLevel),
      maxHP_(maxHP),
      hp_(maxHP),
      energyStorage_(0),
      attacks_{
          Attack{firstAttackCost, std::move(firstAttackDescription), firstAttackDamage, 0},
          Attack{secondAttackCost, std::move(secondAttackDescription), secondAttackDamage, 0}} {
    if (pokemonType_.empty() || familyName_.empty()) {
        throw std::invalid_argument("Pokemon type and family name cannot be empty.");
    }
    if (evolutionLevel_ < 1 || maxHP_ <= 0 ||
        firstAttackCost < 0 || secondAttackCost < 0 ||
        firstAttackDamage < 0 || secondAttackDamage < 0) {
        throw std::invalid_argument("Pokemon statistics and attack values are invalid.");
    }
}

const std::string& PokemonCard::getPokemonType() const {
    return pokemonType_;
}

int PokemonCard::getHP() const {
    return hp_;
}

int PokemonCard::getMaxHP() const {
    return maxHP_;
}

int PokemonCard::getEnergyStorage() const {
    return energyStorage_;
}

bool PokemonCard::isFainted() const {
    return hp_ == 0;
}

void PokemonCard::attachEnergy(const std::string& energyType) {
    if (energyType != pokemonType_ && energyType != "Colorless") {
        throw std::invalid_argument("Energy type does not match this Pokemon.");
    }

    ++energyStorage_;
    for (Attack& attack : attacks_) {
        std::get<3>(attack) = energyStorage_;
    }
}

int PokemonCard::useAttack(std::size_t attackIndex) {
    if (attackIndex >= attacks_.size()) {
        throw std::out_of_range("Attack index is out of range.");
    }
    if (isFainted()) {
        throw std::logic_error("A fainted Pokemon cannot attack.");
    }

    const Attack& attack = attacks_[attackIndex];
    const int energyCost = std::get<0>(attack);
    if (energyStorage_ < energyCost) {
        throw std::logic_error("Not enough energy to use this attack.");
    }

    energyStorage_ -= energyCost;
    for (Attack& storedAttack : attacks_) {
        std::get<3>(storedAttack) = energyStorage_;
    }
    return std::get<2>(attack);
}

void PokemonCard::receiveDamage(int damage) {
    if (damage < 0) {
        throw std::invalid_argument("Damage cannot be negative.");
    }
    hp_ = std::max(0, hp_ - damage);
}

void PokemonCard::heal() {
    hp_ = maxHP_;
}

void PokemonCard::displayInfo() const {
    std::cout << "Pokemon Card - Name: " << getCardName()
              << ", Type: " << pokemonType_
              << ", Evolution Level: " << evolutionLevel_
              << ", Family: " << familyName_
              << ", HP: " << hp_ << '/' << maxHP_ << '\n';

    for (std::size_t index = 0; index < attacks_.size(); ++index) {
        const Attack& attack = attacks_[index];
        std::cout << "  Attack #" << index
                  << ": " << std::get<1>(attack)
                  << ", Cost: " << std::get<0>(attack)
                  << ", Damage: " << std::get<2>(attack)
                  << ", Current energy storage: " << std::get<3>(attack) << '\n';
    }
}
