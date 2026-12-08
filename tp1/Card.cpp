#include "Card.h"

#include <utility>

Card::Card(std::string cardName)
    : cardName_(std::move(cardName)) {}

const std::string& Card::getCardName() const {
    return cardName_;
}
