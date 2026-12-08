#ifndef CARD_H
#define CARD_H

#include <string>

class Card {
public:
    explicit Card(std::string cardName);
    virtual ~Card() = default;

    const std::string& getCardName() const;
    virtual void displayInfo() const = 0;

private:
    std::string cardName_;
};

#endif
