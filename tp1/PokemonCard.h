#ifndef POKEMON_CARD_H
#define POKEMON_CARD_H

#include "Card.h"

#include <string>
#include <tuple>
#include <vector>

class PokemonCard : public Card {
public:
    using Attack = std::tuple<int, std::string, int, int>;

    PokemonCard(std::string cardName,
                std::string pokemonType,
                std::string familyName,
                int evolutionLevel,
                int maxHP,
                int firstAttackCost,
                std::string firstAttackDescription,
                int firstAttackDamage,
                int secondAttackCost,
                std::string secondAttackDescription,
                int secondAttackDamage);

    const std::string& getPokemonType() const;
    int getHP() const;
    int getMaxHP() const;
    int getEnergyStorage() const;
    bool isFainted() const;

    void attachEnergy(const std::string& energyType);
    int useAttack(std::size_t attackIndex);
    void receiveDamage(int damage);
    void heal();
    void displayInfo() const override;

private:
    std::string pokemonType_;
    std::string familyName_;
    int evolutionLevel_;
    int maxHP_;
    int hp_;
    int energyStorage_;
    std::vector<Attack> attacks_;
};

#endif
