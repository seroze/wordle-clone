// Stage 4 + 5: full interactive Wordle, random secret from a word file,
// ANSI-coloured tiles when running in a real terminal.
//
// Usage:
//   ./wordle [word-file] [seed]
// Defaults: word-file=data/words.txt, seed=non-deterministic (random_device).
// Pass an integer seed to play the same game twice — handy for testing.

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <exception>
#include <iostream>
#include <optional>
#include <random>
#include <string>
#include <string_view>
#include <utility>

#include <unistd.h>   // isatty(), STDOUT_FILENO — POSIX (works on Linux/WSL/macOS)

#include "Game.h"
#include "WordList.h"

using namespace wordle;

namespace {

    // Detect whether stdout is connected to a terminal. If it's a pipe
    // or file, we skip ANSI colour codes so they don't show up as garbage.
    bool stdout_is_tty() {
        return ::isatty(STDOUT_FILENO) != 0;
    }

    // ANSI escape sequences. `\x1b` is ESC. The general form is
    // ESC[<params>m, where params set foreground/background colour.
    constexpr const char* kReset       = "\x1b[0m";
    constexpr const char* kStyleGreen  = "\x1b[30;42m";   // black fg, green bg
    constexpr const char* kStyleYellow = "\x1b[30;43m";   // black fg, yellow bg
    constexpr const char* kStyleGray   = "\x1b[37;100m";  // white fg, dark-gray bg

    char to_lower_safe(char c) {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    char to_upper_safe(char c) {
        return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    bool is_alpha_safe(char c) {
        return std::isalpha(static_cast<unsigned char>(c)) != 0;
    }
    bool is_space_safe(char c) {
        return std::isspace(static_cast<unsigned char>(c)) != 0;
    }

    void trim(std::string& s) {
        s.erase(s.begin(),
                std::find_if(s.begin(), s.end(),
                             [](char c) { return !is_space_safe(c); }));
        s.erase(std::find_if(s.rbegin(), s.rend(),
                             [](char c) { return !is_space_safe(c); }).base(),
                s.end());
    }

    // Length + alphabetic + lowercase. The dictionary check happens later.
    std::optional<std::string> normalize_guess(std::string line) {
        trim(line);
        if (line.size() != static_cast<std::size_t>(kWordLength)) {
            std::cout << "  > guess must be exactly " << kWordLength
                      << " letters.\n";
            return std::nullopt;
        }
        for (char& c : line) {
            if (!is_alpha_safe(c)) {
                std::cout << "  > letters only, please.\n";
                return std::nullopt;
            }
            c = to_lower_safe(c);
        }
        return line;
    }

    const char* style_for(Feedback f) {
        switch (f) {
            case Feedback::Green:  return kStyleGreen;
            case Feedback::Yellow: return kStyleYellow;
            case Feedback::Gray:   return kStyleGray;
        }
        return kReset;
    }

    char marker_for(Feedback f) {
        switch (f) {
            case Feedback::Green:  return 'G';
            case Feedback::Yellow: return 'Y';
            case Feedback::Gray:   return '.';
        }
        return '?';
    }

    void print_board(const Game& game, bool use_colors) {
        std::cout << '\n';
        for (const auto& attempt : game.history()) {
            std::cout << "  ";
            if (use_colors) {
                // One coloured tile per letter: ` X ` on a coloured background.
                for (std::size_t i = 0; i < attempt.guess.size(); ++i) {
                    std::cout << style_for(attempt.feedback[i])
                              << ' ' << to_upper_safe(attempt.guess[i]) << ' '
                              << kReset;
                }
                std::cout << '\n';
            } else {
                // Fallback for pipes/files: letter row + marker row.
                for (char c : attempt.guess) {
                    std::cout << ' ' << to_upper_safe(c) << ' ';
                }
                std::cout << "\n  ";
                for (Feedback f : attempt.feedback) {
                    std::cout << '[' << marker_for(f) << ']';
                }
                std::cout << '\n';
            }
        }
    }

    std::string to_upper(std::string s) {
        for (char& c : s) c = to_upper_safe(c);
        return s;
    }

}  // namespace

int main(int argc, char* argv[]) {
    const std::string word_file = (argc > 1) ? argv[1] : "data/words.txt";

    // Optional fixed seed from argv[2] for deterministic runs.
    std::optional<std::uint32_t> seed_override;
    if (argc > 2) {
        try {
            seed_override = static_cast<std::uint32_t>(std::stoul(argv[2]));
        } catch (...) {
            std::cerr << "error: seed must be a non-negative integer\n";
            return 1;
        }
    }

    try {
        WordList wordlist(word_file);

        // Modern <random>: an engine (mt19937) holds state; distributions
        // turn that state into the type/range you want. Seeding from
        // std::random_device gives non-deterministic startup; an explicit
        // integer seed makes runs reproducible.
        std::mt19937 rng;
        if (seed_override) {
            rng.seed(*seed_override);
        } else {
            std::random_device rd;
            rng.seed(rd());
        }

        Game game(wordlist.random_word(rng));
        const bool use_colors = stdout_is_tty();

        std::cout << "=== Wordle clone ===\n"
                  << "Loaded " << wordlist.size() << " words from "
                  << word_file << ".\n"
                  << "Guess the " << kWordLength
                  << "-letter word. You have " << kMaxGuesses << " tries.\n";

        while (!game.is_over()) {
            std::cout << "\n[" << game.guesses_remaining()
                      << " left]  guess> " << std::flush;

            std::string line;
            if (!std::getline(std::cin, line)) {
                std::cout << "\n(end of input)\n";
                break;
            }

            auto maybe = normalize_guess(std::move(line));
            if (!maybe) continue;
            if (!wordlist.contains(*maybe)) {
                std::cout << "  > '" << *maybe
                          << "' isn't in my word list.\n";
                continue;
            }

            game.submit_guess(*maybe);
            print_board(game, use_colors);
        }

        std::cout << '\n';
        if (game.is_won()) {
            const auto n = game.history().size();
            std::cout << "You won in " << n
                      << (n == 1 ? " guess" : " guesses") << "!\n";
        } else if (game.is_lost()) {
            std::cout << "Out of guesses! The word was "
                      << to_upper(game.secret()) << ".\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        std::cerr << "usage: " << argv[0] << " [word-file] [seed]\n";
        return 1;
    }
    return 0;
}
