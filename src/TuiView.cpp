// Stephen Foster - OOP 2143 - Dr. Griffin
// This program allows the user to play a game of Blackjack
// and competes against the dealer. Includes betting, hitting
// standing, and tracking the player's chip count. This game
// uses the concepts we learned in class : Inheritance, 
// Polymorphism, Composition, Classes, Objects, and Constructors. 

#include "TuiView.hpp"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <algorithm>
#include <string>
#include <vector>

using namespace ftxui;

// Initializes the Blackjack game interface
TuiView::TuiView(Blackjack& game) : game_(game) {}

// Starts the Blackjack game
void TuiView::run() {
    auto screen = ScreenInteractive::TerminalOutput();
    int chosenBet = 10;
    std::string message = "Choose a bet, then press B to deal.";

    // Displays the cards and hides the dealer's second card
    auto cardRow = [&](const Hand& hand, bool hidden) -> Element {
        Elements cards;
        for (int i = 0; i < hand.size(); i++) {
            if (hidden && i == 1) {
                cards.push_back(text(" ?? ") | color(Color::Cyan) | border);
            } else {
                const Card& card = hand.at(i);
                Color ink = (card.suit() == 1 || card.suit() == 2)
                    ? Color::Red : Color::White;
                cards.push_back(text(" " + card.rankSymbol() + card.suitSymbol() + " ") | color(ink) | border);
            }
        }
        return hbox(std::move(cards));
    };

    // Displays the game table, cards, chips, and current bet
    auto content = Renderer([&] {
        Elements parts;
        parts.push_back(text("BLACKJACK") | bold | center | color(Color::Yellow));
        parts.push_back(separator());
        parts.push_back(text("Chips: " + std::to_string(game_.chips()) +
            "    Current bet: " + std::to_string(game_.currentBet()) +
            "    Selected bet: " + std::to_string(chosenBet)));
        parts.push_back(separator());

        // Displays the dealer's and player's hands and totals
        if (game_.dealerHand().size() > 0) {
            std::string dealerTotal = game_.dealerHoleHidden()
                ? "?" : std::to_string(Blackjack::handValue(game_.dealerHand()));
            parts.push_back(text("Dealer (" + dealerTotal + ")"));
            parts.push_back(cardRow(game_.dealerHand(), game_.dealerHoleHidden()));
            parts.push_back(separator());
            parts.push_back(text("Player (" + std::to_string(Blackjack::handValue(game_.playerHand())) + ")"));
            parts.push_back(cardRow(game_.playerHand(), false));
        }
        parts.push_back(separator());

        // Shows the controls for the current game phase
        if (game_.phase() == Phase::Betting)
            parts.push_back(text("UP/DOWN: change bet   B: deal   Q: quit"));
        else if (game_.phase() == Phase::PlayerTurn)
            parts.push_back(text("H: hit   S: stand   Q: quit"));
        else if (game_.phase() == Phase::RoundOver)
            parts.push_back(text("N/ENTER: next round   Q: quit"));
        else parts.push_back(text("Out of chips! Press Q to exit."));
        parts.push_back(text(message) | color(Color::Yellow));
        return vbox(std::move(parts)) | border | size(WIDTH, GREATER_THAN, 52);
    });

    // Handles the keyboard input for the game
    auto events = CatchEvent(content, [&](Event event) {

        // Hitting the 'q' key allows the player to quit the game
        if (event == Event::Character('q') || event == Event::Character('Q')) {
            screen.ExitLoopClosure()();
            return true;
        }
        // Allows the player to change their bet and deal cards
        if (game_.phase() == Phase::Betting) {
            if (event == Event::ArrowUp) {
                chosenBet = std::min(game_.chips(), chosenBet + 1);
                return true;
            }
            if (event == Event::ArrowDown) {
                chosenBet = std::max(1, chosenBet - 1);
                return true;
            }
            if (event == Event::Character('b') || event == Event::Character('B')) {
                if (game_.startRound(chosenBet)) {
                    message = game_.phase() == Phase::RoundOver
                        ? Blackjack::outcomeName(game_.outcome()) : "Hit or stand?";
                } else message = "Invalid bet!";
                return true;
            }

            // Understands the player's Hit and Stand choices
        } else if (game_.phase() == Phase::PlayerTurn) {
            if (event == Event::Character('h') || event == Event::Character('H')) {
                game_.hit();
                message = game_.phase() == Phase::RoundOver
                    ? Blackjack::outcomeName(game_.outcome()) : "Card drawn. Hit or stand?";
                return true;
            }
            if (event == Event::Character('s') || event == Event::Character('S')) {
                game_.stand();
                message = Blackjack::outcomeName(game_.outcome());
                return true;
            }

            // Starts new round after the previous round ends
        } else if (game_.phase() == Phase::RoundOver) {
            if (event == Event::Character('n') || event == Event::Character('N') || event == Event::Return) {
                game_.nextRound();
                chosenBet = std::min(10, std::max(1, game_.chips()));
                message = game_.phase() == Phase::GameOver
                    ? "Game over!" : "Choose a bet, then press B to deal.";
                return true;
            }
        }
        return false;
    });
    // Runs the interactive terminal interface
    screen.Loop(events);
}
