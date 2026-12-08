#include "EnergyCard.h"
#include "Player.h"
#include "PokemonCard.h"
#include "TrainerCard.h"

#include <iostream>

int main() {
    Player player1("Hadi");
    player1.addCardToBench(new EnergyCard("Electric"));
    player1.addCardToBench(new EnergyCard("Electric"));
    player1.addCardToBench(
        new TrainerCard("Ash", "heal all your action pokemon"));
    player1.addCardToBench(new PokemonCard(
        "Pikachu", "Electric", "Pikachu", 2, 100,
        2, "Thunderbolt", 30,
        2, "Thunder Storm", 50));
    player1.activatePokemonCard(3);
    player1.attachEnergyCard(0, 0);
    player1.attachEnergyCard(0, 0);

    Player player2("German");
    player2.addCardToBench(new EnergyCard("Grass"));
    player2.addCardToBench(new EnergyCard("Grass"));
    player2.addCardToBench(new EnergyCard("Grass"));
    player2.addCardToBench(
        new TrainerCard("Brock", "heal all your action pokemon"));
    player2.addCardToBench(new PokemonCard(
        "Bulbasaur", "Grass", "Bulbasaur", 1, 100,
        2, "Leech Seed", 15,
        3, "Vine Whip", 25));
    player2.activatePokemonCard(4);
    player2.attachEnergyCard(0, 0);
    player2.attachEnergyCard(0, 0);
    player2.attachEnergyCard(0, 0);

    player1.attack(0, player2, 0);
    player2.attack(0, player1, 0);
    player2.useTrainerCard(0);

    player1.dispAction();
    player1.dispBench();
    player2.dispAction();
    player2.dispBench();

    return 0;
}
