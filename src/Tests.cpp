#include "Blackjack.hpp"
#include <iostream>
#include <string>

// Keeps track of passed and failed tests
static int passed = 0;
static int failed = 0;

// Checks to see if a test has passed or fails
static void check(const std::string& name, bool condition) {
    std::cout << (condition ? "PASS: " : "FAIL: ") << name << "\n";
    if (condition) passed++; else failed++;
}
// Creates a hand using specific cards for testing
static Hand makeHand(std::initializer_list<int> cards) {
    Hand hand;
    for (int value : cards) hand.addCard(Card(value));
    return hand;
}

// Runs all the Blackjack tests
int runTests() {

    // Tests card values, Aces, and busts
    check("Ace + King = 21 and natural", Blackjack::handValue(makeHand({0, 12})) == 21 && Blackjack::isNatural(makeHand({0, 12})));
    check("Ace + Six = soft 17", Blackjack::handValue(makeHand({0, 5})) == 17 && Blackjack::isSoft(makeHand({0, 5})));
    check("Ace + Six + Ten = hard 17", Blackjack::handValue(makeHand({0, 5, 9})) == 17 && !Blackjack::isSoft(makeHand({0, 5, 9})));
    check("Ace + Ace + Nine = 21", Blackjack::handValue(makeHand({0, 13, 8})) == 21);
    check("King + Queen + Five bust", Blackjack::handValue(makeHand({12, 11, 4})) > 21);

    // Checks that hitting during betting is not allowed
    Blackjack wrongPhase;
    check("Hit during Betting is rejected", !wrongPhase.hit() && wrongPhase.chips() == 100 && wrongPhase.phase() == Phase::Betting);

    // Checks that the dealer stands on soft 17
    Blackjack soft17;
    soft17.setNextDeck(Deck({Card(9), Card(0), Card(6), Card(5), Card(12)}));
    soft17.startRound(10);  // Player 10+7=17; dealer A+6 = soft 17
    soft17.stand();
    check("Dealer stands on soft 17", soft17.dealerHand().size() == 2 && soft17.outcome() == Outcome::Push);

    // CHecks that the dealer hits when their total is 16
    Blackjack dealer16;
    dealer16.setNextDeck(Deck({Card(9), Card(8), Card(6), Card(6), Card(1)}));
    dealer16.startRound(10);  // Dealer 9+7 = 16; draws 2
    dealer16.stand();
    check("Dealer hits on 16", dealer16.dealerHand().size() == 3 && Blackjack::handValue(dealer16.dealerHand()) == 18);

    // Tests the 3:2 payout for a natural Blackjack
    Blackjack natural;
    natural.setNextDeck(Deck({Card(0), Card(8), Card(12), Card(6)}));
    natural.startRound(10);
    check("Natural blackjack wins 3:2", natural.outcome() == Outcome::PlayerBlackjack && natural.chips() == 115);

    // Checks that twp natural Blackjacks result in a push
    Blackjack bothNatural;
    bothNatural.setNextDeck(Deck({Card(0), Card(13), Card(12), Card(25)}));
    bothNatural.startRound(10);
    check("Both natural blackjacks push", bothNatural.outcome() == Outcome::Push && bothNatural.chips() == 100);

    // Checks that the dealer wins with a natural Blackjack
    Blackjack dealerNatural;
    dealerNatural.setNextDeck(Deck({Card(5), Card(13), Card(6), Card(25)}));
    dealerNatural.startRound(10);
    check("Dealer-only blackjack wins", dealerNatural.outcome() == Outcome::DealerWin && dealerNatural.chips() == 90);

    // Checks that the round ends when the player busts
    Blackjack busted;
    busted.setNextDeck(Deck({Card(9), Card(5), Card(8), Card(6), Card(12)}));
    busted.startRound(10);
    busted.hit();
    check("Player bust ends immediately", busted.outcome() == Outcome::PlayerBust && busted.dealerHand().size() == 2);

    // Checks that the game ends when chips reach zero
    Blackjack noChips(1);
    noChips.setNextDeck(Deck({Card(9), Card(8), Card(7), Card(9), Card(12)}));
    noChips.startRound(1);
    noChips.hit();
    noChips.nextRound();
    check("Zero chips ends game", noChips.phase() == Phase::GameOver);

    // Will display the total passed and failed tests
    std::cout << "\n" << passed << " passed, " << failed << " failed.\n";

    // Returns 0 if all tests pass, otherwise it will return 1
    return failed == 0 ? 0 : 1;
}
