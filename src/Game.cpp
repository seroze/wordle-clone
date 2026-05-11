#include "Game.h"

#include <array>
#include <cassert>   // for assert()
#include <utility>   // for std::move

namespace wordle {

    FeedbackRow judge(std::string_view secret, std::string_view guess) {
        assert(secret.size() == kWordLength);
        assert(guess.size()  == kWordLength);   // was: kWorkdLength (typo)

        FeedbackRow result{};

        std::array<int, 26> remaining{};

        for (char ch : secret) {
            ++remaining[ch - 'a'];   // was: c - 'a' (variable was named ch)
        }

        // Pass 1: greens
        for (int i = 0; i < kWordLength; ++i) {
            if (guess[i] == secret[i]) {
                result[i] = Feedback::Green;
                --remaining[guess[i] - 'a'];
            }
        }

        // Pass 2: yellows.
        // For each non-green letter, claim a remaining copy if one exists.
        for (int i = 0; i < kWordLength; ++i) {
            if (result[i] == Feedback::Green) continue;

            int idx = guess[i] - 'a';
            if (remaining[idx] > 0) {
                result[i] = Feedback::Yellow;
                --remaining[idx];
            }
            // else stays Gray (the default)
        }

        return result;
    }

    Game::Game(std::string secret) : secret_(std::move(secret)) {
        assert(secret_.size() == kWordLength);
    }

    FeedbackRow Game::submit_guess(std::string_view guess) {
        FeedbackRow fb = judge(secret_, guess);
        history_.push_back({std::string(guess), fb});
        return fb;
    }

    bool Game::is_won() const {
        if (history_.empty()) return false;
        for (Feedback f : history_.back().feedback) {
            if (f != Feedback::Green) return false;
        }
        return true;
    }

    bool Game::is_lost() const {
        return !is_won() && static_cast<int>(history_.size()) >= kMaxGuesses;
    }

    int Game::guesses_remaining() const {
        return kMaxGuesses - static_cast<int>(history_.size());
    }

}  // namespace wordle
