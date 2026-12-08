#ifndef PLAYER_H
#define PLAYER_H

#include "Card.h"
#include "PokemonCard.h"

#include <string>
#include <vector>

class Player {
public:
    explicit Player(std::string playerName);
    ~Player();

    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    const std::string& getPlayerName() const;
    void addCardToBench(Card* card);
    void activatePokemonCard(std::size_t benchIndex);
    void attachEnergyCard(std::size_t pokemonIndex, std::size_t benchIndex);
    void useTrainerCard(std::size_t benchIndex);
    void attack(std::size_t attackIndex, Player& opponent, std::size_t targetPokemonIndex);
    void dispAction() const;
    void dispBench() const;

private:
    std::string playerName_;
    std::vector<Card*> benchCards_;
    std::vector<PokemonCard*> actionCards_;
};

#endif
