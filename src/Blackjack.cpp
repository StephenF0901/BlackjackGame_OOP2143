#include "Blackjack.hpp"

Blackjack::Blackjack(int startingChips) : chips_(startingChips)
{
    if (chips_ <= 0)
    {
        phase_ = Phase::GameOver;
    }
}

void Blackjack::setNextDeck(const Deck& deck)
{
    stackedDeck_ = deck;
    useStackedDeck_ = true;
}

bool Blackjack::startRound(int bet)
{
    if (phase_ != Phase::Betting || bet < 1 || bet > chips_)
    {
        return false;
    }

    bet_ = bet;
    chips_ -= bet_;
    player_.clear();
    dealer_.clear();
    outcome_ = Outcome::None;
    holeHidden_ = true;

    if (useStackedDeck_)
    {
        deck_ = stackedDeck_;
        useStackedDeck_ = false;
    }
    else
    {
        deck_ = Deck();  // Fresh, shuffled deck every round.
    }

    // Required deal order: player, dealer, player, dealer.
    player_.addCard(deck_.deal());
    dealer_.addCard(deck_.deal());
    player_.addCard(deck_.deal());
    dealer_.addCard(deck_.deal());

    bool playerNatural = isNatural(player_);
    bool dealerNatural = isNatural(dealer_);

    if (playerNatural && dealerNatural)
    {
        finishRound(Outcome::Push);
    }
    else if (playerNatural)
    {
        finishRound(Outcome::PlayerBlackjack);
    }
    else if (dealerNatural)
    {
        finishRound(Outcome::DealerWin);
    }
    else
    {
        phase_ = Phase::PlayerTurn;
    }

    return true;
}

bool Blackjack::hit()
{
    if (phase_ != Phase::PlayerTurn)
    {
        return false;
    }

    player_.addCard(deck_.deal());

    if (handValue(player_) > 21)
    {
        finishRound(Outcome::PlayerBust);
    }

    return true;
}

bool Blackjack::stand()
{
    if (phase_ != Phase::PlayerTurn)
    {
        return false;
    }

    holeHidden_ = false;

    // Dealer hits on 16 or lower and stands on all 17s.
    while (handValue(dealer_) <= 16)
    {
        dealer_.addCard(deck_.deal());
    }

    if (handValue(dealer_) > 21)
    {
        finishRound(Outcome::DealerBust);
    }
    else if (handValue(player_) > handValue(dealer_))
    {
        finishRound(Outcome::PlayerWin);
    }
    else if (handValue(player_) < handValue(dealer_))
    {
        finishRound(Outcome::DealerWin);
    }
    else
    {
        finishRound(Outcome::Push);
    }

    return true;
}

void Blackjack::finishRound(Outcome result)
{
    outcome_ = result;
    holeHidden_ = false;

    if (result == Outcome::PlayerBlackjack)
    {
        // Return the original bet plus the 3:2 winnings.
        chips_ += bet_ + (bet_ * 3 / 2);
    }
    else if (result == Outcome::PlayerWin || result == Outcome::DealerBust)
    {
        chips_ += bet_ * 2;
    }
    else if (result == Outcome::Push)
    {
        chips_ += bet_;
    }

    phase_ = Phase::RoundOver;
}

bool Blackjack::nextRound()
{
    if (phase_ != Phase::RoundOver)
    {
        return false;
    }

    bet_ = 0;
    phase_ = (chips_ > 0) ? Phase::Betting : Phase::GameOver;
    return true;
}

Phase Blackjack::phase() const
{
    return phase_;
}

Outcome Blackjack::outcome() const
{
    return outcome_;
}

int Blackjack::chips() const
{
    return chips_;
}

int Blackjack::currentBet() const
{
    return bet_;
}

const Hand& Blackjack::playerHand() const
{
    return player_;
}

const Hand& Blackjack::dealerHand() const
{
    return dealer_;
}

bool Blackjack::dealerHoleHidden() const
{
    return holeHidden_;
}

int Blackjack::handValue(const Hand& hand)
{
    int total = 0;
    int aces = 0;

    for (int i = 0; i < hand.size(); i++)
    {
        int rank = hand.at(i).rank();

        if (rank == 0)
        {
            total += 11;
            aces++;
        }
        else if (rank >= 10)
        {
            total += 10;
        }
        else
        {
            total += rank + 1;
        }
    }

    // Turn as many Aces from 11 into 1 as needed to avoid busting.
    while (total > 21 && aces > 0)
    {
        total -= 10;
        aces--;
    }

    return total;
}

bool Blackjack::isSoft(const Hand& hand)
{
    int total = 0;
    int aces = 0;

    for (int i = 0; i < hand.size(); i++)
    {
        int rank = hand.at(i).rank();

        if (rank == 0)
        {
            total += 11;
            aces++;
        }
        else if (rank >= 10)
        {
            total += 10;
        }
        else
        {
            total += rank + 1;
        }
    }

    while (total > 21 && aces > 0)
    {
        total -= 10;
        aces--;
    }

    return aces > 0;
}

bool Blackjack::isNatural(const Hand& hand)
{
    return hand.size() == 2 && handValue(hand) == 21;
}

std::string Blackjack::outcomeName(Outcome result)
{
    switch (result)
    {
    case Outcome::PlayerBlackjack:
        return "BLACKJACK! You win 3:2!";
    case Outcome::PlayerWin:
        return "You win!";
    case Outcome::DealerWin:
        return "Dealer wins.";
    case Outcome::Push:
        return "Push! Your bet is returned.";
    case Outcome::PlayerBust:
        return "Bust! You lose.";
    case Outcome::DealerBust:
        return "Dealer busts! You win!";
    default:
        return "";
    }
}
