#ifndef TRAINER_CARD_H
#define TRAINER_CARD_H

#include "Card.h"
#include "PokemonCard.h"

#include <string>
#include <vector>

class TrainerCard : public Card {
public:
    TrainerCard(std::string cardName, std::string trainerEffect);

    const std::string& getTrainerEffect() const;
    void applyEffect(const std::vector<PokemonCard*>& actionCards) const;
    void displayInfo() const override;

private:
    std::string trainerEffect_;
};

#endif
