#include "Deck.hpp"
#include <algorithm>
#include <random>
#include <stdexcept>

// Creates a standard 52 card deck and shuffles it
Deck::Deck()
{
    for (int value = 0; value < 52; value++)
    {
        cards_.push_back(Card(value));
    }

    shuffle();
}

// Creates a deck with specific cards for testing
Deck::Deck(const std::vector<Card>& cards) : cards_(cards)
{
}

// Randomly shuffles the cards and resets the deck position
void Deck::shuffle()
{
    static std::mt19937 generator(std::random_device{}());
    std::shuffle(cards_.begin(), cards_.end(), generator);
    next_ = 0;
}

// Deals the next card frim the deck
// Throws an error if no cards are left
Card Deck::deal()
{
    if (next_ >= static_cast<int>(cards_.size()))
    {
        throw std::out_of_range("There are no cards left in the deck");
    }

    return cards_[next_++];
}
