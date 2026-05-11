#pragma once

#include <array>
#include <string>        // needed for std::string members (not just string_view)
#include <string_view>
#include <vector>

namespace wordle {

    constexpr int kWordLength = 5;
    constexpr int kMaxGuesses = 6;

    enum class Feedback {
        Gray,    // letter not in the secret
        Yellow,  // letter in secret, wrong position
        Green,   // letter in secret, correct position
    };

    // using is the modern replacement for 'typedef'. Reads left to right.
    using FeedbackRow = std::array<Feedback, kWordLength>;

    FeedbackRow judge(std::string_view secret, std::string_view guess);

    class Game {
    public:
        Game(std::string secret);

        // submits a guess. Pre: guess is kWordLength lowercase letters.
        FeedbackRow submit_guess(std::string_view guess);

        bool is_won() const;
        bool is_lost() const;
        bool is_over() const { return is_won() || is_lost(); }

        int guesses_remaining() const;

        struct Attempt {
            std::string guess;
            FeedbackRow feedback;
        };   // ← struct definitions need a trailing semicolon

        // Return-by-const-reference: no copy, caller can't mutate
        const std::vector<Attempt>& history() const { return history_; }

        // The secret, exposed so the UI can reveal it on a loss.
        // Trust-the-caller — don't peek mid-game.
        const std::string& secret() const { return secret_; }

    private:
        std::string secret_;
        std::vector<Attempt> history_;
    };   // ← class definitions also need a trailing semicolon

}  // namespace wordle
