#include "Player.h"

#include "EnergyCard.h"
#include "TrainerCard.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

Player::Player(std::string playerName)
    : playerName_(std::move(playerName)) {
    if (playerName_.empty()) {
        throw std::invalid_argument("Player name cannot be empty.");
    }
}

Player::~Player() {
    for (Card* card : benchCards_) {
        delete card;
    }
    for (PokemonCard* card : actionCards_) {
        delete card;
    }
}

const std::string& Player::getPlayerName() const {
    return playerName_;
}

void Player::addCardToBench(Card* card) {
    if (card == nullptr) {
        throw std::invalid_argument("Cannot add a null card to the bench.");
    }
    const bool alreadyOwned =
        std::find(benchCards_.begin(), benchCards_.end(), card) != benchCards_.end() ||
        std::find(actionCards_.begin(), actionCards_.end(), card) != actionCards_.end();
    if (alreadyOwned) {
        throw std::invalid_argument("The player already owns this card.");
    }
    benchCards_.push_back(card);
}

void Player::activatePokemonCard(std::size_t benchIndex) {
    if (benchIndex >= benchCards_.size()) {
        throw std::out_of_range("Bench card index is out of range.");
    }

    PokemonCard* pokemon = dynamic_cast<PokemonCard*>(benchCards_[benchIndex]);
    if (pokemon == nullptr) {
        throw std::invalid_argument("The selected bench card is not a Pokemon.");
    }
    if (pokemon->isFainted()) {
        throw std::logic_error("A fainted Pokemon cannot be activated.");
    }

    actionCards_.push_back(pokemon);
    benchCards_.erase(benchCards_.begin() + static_cast<std::ptrdiff_t>(benchIndex));
}

void Player::attachEnergyCard(std::size_t pokemonIndex, std::size_t benchIndex) {
    if (pokemonIndex >= actionCards_.size()) {
        throw std::out_of_range("Active Pokemon index is out of range.");
    }
    if (benchIndex >= benchCards_.size()) {
        throw std::out_of_range("Bench card index is out of range.");
    }

    EnergyCard* energy = dynamic_cast<EnergyCard*>(benchCards_[benchIndex]);
    if (energy == nullptr) {
        throw std::invalid_argument("The selected bench card is not an energy card.");
    }

    actionCards_[pokemonIndex]->attachEnergy(energy->getEnergyType());
    benchCards_.erase(benchCards_.begin() + static_cast<std::ptrdiff_t>(benchIndex));
    delete energy;
}

void Player::useTrainerCard(std::size_t benchIndex) {
    if (benchIndex >= benchCards_.size()) {
        throw std::out_of_range("Bench card index is out of range.");
    }

    TrainerCard* trainer = dynamic_cast<TrainerCard*>(benchCards_[benchIndex]);
    if (trainer == nullptr) {
        throw std::invalid_argument("The selected bench card is not a trainer card.");
    }
    trainer->applyEffect(actionCards_);
    benchCards_.erase(benchCards_.begin() + static_cast<std::ptrdiff_t>(benchIndex));
    delete trainer;
}

void Player::attack(std::size_t attackIndex,
                    Player& opponent,
                    std::size_t targetPokemonIndex) {
    if (actionCards_.empty()) {
        throw std::logic_error("The player has no active Pokemon.");
    }
    if (targetPokemonIndex >= opponent.actionCards_.size()) {
        throw std::out_of_range("Opponent Pokemon index is out of range.");
    }
    if (opponent.actionCards_[targetPokemonIndex]->isFainted()) {
        throw std::logic_error("The target Pokemon has already fainted.");
    }

    const int damage = actionCards_.front()->useAttack(attackIndex);
    opponent.actionCards_[targetPokemonIndex]->receiveDamage(damage);
    std::cout << playerName_ << "'s " << actionCards_.front()->getCardName()
              << " deals " << damage << " damage to "
              << opponent.playerName_ << "'s "
              << opponent.actionCards_[targetPokemonIndex]->getCardName() << ".\n";
}

void Player::dispAction() const {
    std::cout << "Action cards for Player " << playerName_ << ":\n";
    if (actionCards_.empty()) {
        std::cout << "  (none)\n";
        return;
    }
    for (const PokemonCard* card : actionCards_) {
        card->displayInfo();
    }
}

void Player::dispBench() const {
    std::cout << "Bench cards for Player " << playerName_ << ":\n";
    if (benchCards_.empty()) {
        std::cout << "  (empty)\n";
        return;
    }
    for (const Card* card : benchCards_) {
        card->displayInfo();
    }
}
