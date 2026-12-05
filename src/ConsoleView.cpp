#include "ConsoleView.hpp"
#include <iostream>
#include <sstream>
#include <string>

// Connects to the console interface to the Blackjack game
ConsoleView::ConsoleView(Blackjack& game) : game_(game)
{
}

// Displays the Blackjack table, chips, and cards
void ConsoleView::showTable() const
{
    std::cout << "\n========================================\n";
    std::cout << "                BLACKJACK               \n";
    std::cout << "========================================\n";
    std::cout << "Chips: " << game_.chips()
              << "    Current bet: " << game_.currentBet() << "\n";

    if (game_.dealerHand().size() == 0)
    {
        return;
    }

    std::cout << "\nDealer: ";

    // Displays the dealer's cards while hiding the second card
    for (int i = 0; i < game_.dealerHand().size(); i++)
    {
        if (i == 1 && game_.dealerHoleHidden())
        {
            std::cout << "[HIDDEN] ";
        }
        else
        {
            std::cout << game_.dealerHand().at(i).toString() << " ";
        }
    }

    // Displays the dealer's total once the hidden card is revealed
    if (!game_.dealerHoleHidden())
    {
        std::cout << " (Total: "
                  << Blackjack::handValue(game_.dealerHand()) << ")";
    }

    std::cout << "\nPlayer: ";

    // Displays the player's cards and the hand total
    for (int i = 0; i < game_.playerHand().size(); i++)
    {
        std::cout << game_.playerHand().at(i).toString() << " ";
    }

    std::cout << " (Total: "
              << Blackjack::handValue(game_.playerHand()) << ")\n";
}

// Runs the text-based Blackjack game
void ConsoleView::run()
{
    std::cout << "\nWelcome to Blackjack!\n";
    std::cout << "Start with 100 chips. Type Q to quit.\n";

    std::string input;

    // Keeps the game running until it ends or the player quits
    while (game_.phase() != Phase::GameOver)
    {
        // Allows the player to enter a bet or quit
        if (game_.phase() == Phase::Betting)
        {
            std::cout << "\nChips: " << game_.chips()
                      << " | Enter bet (1-" << game_.chips()
                      << ") or Q to quit: ";

            if (!std::getline(std::cin, input))
            {
                return;
            }

            if (input == "q" || input == "Q")
            {
                return;
            }

            // Checks that the bet is a valid whole number
            std::stringstream stream(input);
            int bet;
            char extra;

            if (!(stream >> bet) || (stream >> extra) || !game_.startRound(bet))
            {
                std::cout << "Invalid bet. Enter a whole number from 1 to "
                          << game_.chips() << ".\n";
            }
        }
        
        // Handles the player's Hit, Stand, or Quit choices
        else if (game_.phase() == Phase::PlayerTurn)
        {
            showTable();
            std::cout << "\n[H]it   [S]tand   [Q]uit: ";

            if (!std::getline(std::cin, input))
            {
                return;
            }

            if (input == "h" || input == "H")
            {
                game_.hit();
            }
            else if (input == "s" || input == "S")
            {
                game_.stand();
            }
            else if (input == "q" || input == "Q")
            {
                return;
            }
            else
            {
                std::cout << "Invalid choice. Enter H, S, or Q.\n";
            }
        }

        // Displays the round result and allows another round
        else if (game_.phase() == Phase::RoundOver)
        {
            showTable();
            std::cout << "\n" << Blackjack::outcomeName(game_.outcome()) << "\n";
            std::cout << "\nPress Enter for another round, or Q to quit: ";

            if (!std::getline(std::cin, input))
            {
                return;
            }

            if (input == "q" || input == "Q")
            {
                return;
            }

            game_.nextRound();
        }
    }

    // Displays the game-over message when player's chips run out
    std::cout << "\nGame over! You have no chips left.\n";
}
