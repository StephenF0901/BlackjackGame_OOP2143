#include "Blackjack.hpp"
#include "ConsoleView.hpp"
#include "GameView.hpp"

#ifdef BLACKJACK_WITH_FTXUI
#include "TuiView.hpp"
#endif

#include <iostream>
#include <memory>
#include <string>

// Declares the function used to run the game tests
int runTests();

// Main function that starts the Blackjack program
int main(int argc, char* argv[])
{

    // Checks which game mode the user selected
    std::string mode = "";

    if (argc > 1)
    {
        mode = argv[1];
    }

    // Runs the automated tests when test mode is selected
    if (mode == "--test")
    {
        return runTests();
    }

    // Creates the game and a pointer for the selected interface
    Blackjack game;
    std::unique_ptr<GameView> view;


// Selects the console or FTXUI interface
#ifdef BLACKJACK_WITH_FTXUI
    if (mode == "--text")
    {
        // Creates the text-based game interface
        view = std::make_unique<ConsoleView>(game);
    }
    else
    {
        // Creates the graphical terminal interface
        view = std::make_unique<TuiView>(game);
    }
// Uses the console interface if FTXUI is unavailable
#else
    // Without FTXUI, the executable starts in the playable text mode.
    view = std::make_unique<ConsoleView>(game);
#endif

    // Starts the selected game interface
    view->run();

    // Ends the program
    return 0;
}
