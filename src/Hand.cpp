#include "Hand.hpp"
#include <stdexcept>

// Adds a card to the player's or dealer's hand
void Hand::addCard(const Card& card)
{
    cards_.push_back(card);
}

// Removes all cards from the hand
void Hand::clear()
{
    cards_.clear();
}

// Return's the number of cards in the hand
int Hand::size() const
{
    return static_cast<int>(cards_.size());
}

// Returns a card at the selected index
// Throws an error if the index is invalid
const Card& Hand::at(int index) const
{
    if (index < 0 || index >= size())
    {
        throw std::out_of_range("Invalid card index");
    }

    return cards_.at(index);
}
