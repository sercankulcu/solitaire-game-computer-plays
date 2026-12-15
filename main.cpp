// Computer plays solitaire.
//
// Rules of this patience game:
//   - The 52 cards are shuffled into a stock.
//   - Cards are turned from the stock onto a waste pile three at a time; only the top card of the
//     waste pile can be played. After a card is played, the card under it becomes playable.
//   - Every suit has two foundations: an "up" pile that starts with the ace and is built up
//     (A, 2, 3, ...) and a "down" pile that starts with the king and is built down (K, Q, J, ...).
//   - When the stock is empty, the waste pile is turned over to become the new stock.
//   - The game ends when a whole pass through the stock plays no card. The computer wins when all
//     52 cards are on the foundations.
//
// Usage:
//   solitaire                 play one game and print every pass
//   solitaire --seed 42       play the game with shuffle seed 42 (repeatable)
//   solitaire --games 10000   play 10,000 games silently and print statistics
//   solitaire --quiet         print only the result
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

const int SUITS = 4;
const int RANKS = 13;
const int CARD_COUNT = SUITS * RANKS;
const int DEAL = 3;
const char *SUIT_NAMES[SUITS] = {"Hearts", "Clubs", "Diamonds", "Spades"};
const char SUIT_LETTERS[SUITS] = {'H', 'C', 'D', 'S'};

// A card is a number 0..51: suit = card / 13, rank = card % 13 (0 = ace, 12 = king).
int suitOf(int card) { return card / RANKS; }
int rankOf(int card) { return card % RANKS; }

std::string name(int card)
{
    static const char *RANK_NAMES[RANKS] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    return std::string(RANK_NAMES[rankOf(card)]) + SUIT_LETTERS[suitOf(card)];
}

struct Foundations {
    // Top rank of each pile, or -1 when the pile is empty.
    int up[SUITS];
    int down[SUITS];
    int placed;

    Foundations() : placed(0)
    {
        for (int s = 0; s < SUITS; s++) {
            up[s] = -1;
            down[s] = RANKS;
        }
    }

    // Puts the card on a foundation if the rules allow it.
    bool tryPlace(int card)
    {
        int s = suitOf(card), r = rankOf(card);
        if (r == up[s] + 1 && r < down[s]) {          // next card of the up pile (the ace starts it)
            up[s] = r;
        } else if (r == down[s] - 1 && r > up[s]) {   // next card of the down pile (the king starts it)
            down[s] = r;
        } else {
            return false;
        }
        placed++;
        return true;
    }
};

struct Result {
    bool won;
    int placed;
    int passes;
};

Result play(std::vector<int> stock, bool verbose)
{
    Foundations f;
    std::vector<int> waste;
    int passes = 0;
    bool progress = true;

    while (progress && f.placed < CARD_COUNT) {
        progress = false;
        passes++;
        if (verbose) {
            std::cout << "\nPass " << passes << " (" << stock.size() << " cards in the stock)\n";
        }
        // The stock is a vector whose back is the top card.
        while (!stock.empty()) {
            std::string turned;
            for (int k = 0; k < DEAL && !stock.empty(); k++) {
                waste.push_back(stock.back());
                stock.pop_back();
                turned += (k ? " " : "") + name(waste.back());
            }
            std::string playedNow;
            while (!waste.empty() && f.tryPlace(waste.back())) {
                playedNow += (playedNow.empty() ? "" : " ") + name(waste.back());
                waste.pop_back();
                progress = true;
            }
            if (verbose && !playedNow.empty()) {
                std::cout << "  turned " << turned << "  ->  played " << playedNow << "\n";
            }
        }
        // Turn the waste pile over: its first card becomes the top of the new stock.
        stock.assign(waste.rbegin(), waste.rend());
        waste.clear();
    }

    if (verbose) {
        std::cout << "\nFoundations:\n";
        for (int s = 0; s < SUITS; s++) {
            std::cout << "  " << SUIT_NAMES[s] << ": up to "
                      << (f.up[s] >= 0 ? name(s * RANKS + f.up[s]) : std::string("-"))
                      << ", down to "
                      << (f.down[s] < RANKS ? name(s * RANKS + f.down[s]) : std::string("-")) << "\n";
        }
        if (!stock.empty()) {
            std::cout << "  Left in the stock:";
            for (int card : stock) {
                std::cout << " " << name(card);
            }
            std::cout << "\n";
        }
    }
    Result result = {f.placed == CARD_COUNT, f.placed, passes};
    return result;
}

std::vector<int> shuffledDeck(std::mt19937 &rng)
{
    std::vector<int> deck(CARD_COUNT);
    for (int i = 0; i < CARD_COUNT; i++) {
        deck[i] = i;
    }
    // Fisher-Yates shuffle written out by hand: std::mt19937 produces the same numbers with every
    // compiler, but std::shuffle does not, so this keeps a seed's game identical everywhere.
    for (int i = CARD_COUNT - 1; i > 0; i--) {
        int j = static_cast<int>(rng() % static_cast<unsigned>(i + 1));
        std::swap(deck[i], deck[j]);
    }
    return deck;
}

}  // namespace

int main(int argc, char *argv[])
{
    unsigned seed = std::random_device{}();
    long games = 0;
    bool quiet = false;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc) {
            seed = static_cast<unsigned>(std::strtoul(argv[++i], nullptr, 10));
        } else if (std::strcmp(argv[i], "--games") == 0 && i + 1 < argc) {
            games = std::strtol(argv[++i], nullptr, 10);
        } else if (std::strcmp(argv[i], "--quiet") == 0) {
            quiet = true;
        } else {
            std::cerr << "usage: " << argv[0] << " [--seed N] [--games N] [--quiet]\n";
            return EXIT_FAILURE;
        }
    }
    std::mt19937 rng(seed);

    if (games > 0) {
        long wins = 0, placedTotal = 0;
        for (long g = 0; g < games; g++) {
            Result r = play(shuffledDeck(rng), false);
            wins += r.won;
            placedTotal += r.placed;
        }
        std::cout << "Games: " << games << " (seed " << seed << ")\n"
                  << "Wins: " << wins << " (" << 100.0 * wins / games << "%)\n"
                  << "Average cards placed: " << static_cast<double>(placedTotal) / games << " of "
                  << CARD_COUNT << "\n";
        return EXIT_SUCCESS;
    }

    std::vector<int> deck = shuffledDeck(rng);
    if (!quiet) {
        std::cout << "Seed " << seed << ". Deck from top to bottom:";
        for (auto it = deck.rbegin(); it != deck.rend(); ++it) {
            std::cout << " " << name(*it);
        }
        std::cout << "\n";
    }
    Result r = play(deck, !quiet);
    std::cout << "\n" << (r.won ? "The computer wins!" : "The computer is stuck.") << " " << r.placed
              << " of " << CARD_COUNT << " cards placed in " << r.passes << " passes.\n";
    return EXIT_SUCCESS;
}
