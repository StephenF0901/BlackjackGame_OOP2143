#include "Card.hpp"
#include <stdexcept>

// Creates a card and checks that its value is valid
Card::Card(int value) : value_(value)
{
    if (value < 0 || value > 51)
    {
        throw std::out_of_range("Card value must be between 0 and 51");
    }
}

// Returns the card's assigned value
int Card::getValue() const
{
    return value_;
}

// Determines the card's rank from Ace to King
int Card::rank() const
{
    return value_ % 13;
}

// Determines which suit the card belongs to
int Card::suit() const
{
    return value_ / 13;
}

// Converts the card's rank into it's displayed symbol
std::string Card::rankSymbol() const
{
    const std::string ranks[] = {
        "A", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "J", "Q", "K"
    };

    return ranks[rank()];
}

// Return's the card's suit symbol for the FTXUI display
std::string Card::suitSymbol() const
{
    const std::string suits[] = {"♣", "♦", "♥", "♠"};
    return suits[suit()];
}

// Converts the card into text for the console version
std::string Card::toString() const
{
    // Use ASCII suits for the plain Windows console.
    const std::string suits[] = {"C", "D", "H", "S"};
    return rankSymbol() + suits[suit()];
}
