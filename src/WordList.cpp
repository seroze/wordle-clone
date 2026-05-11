#include "WordList.h"

#include "Game.h"   // for kWordLength

#include <cctype>
#include <fstream>
#include <stdexcept>

namespace wordle {

    namespace {
        char to_lower_safe(char c) {
            return static_cast<char>(
                std::tolower(static_cast<unsigned char>(c))
            );
        }

        bool is_alpha_safe(char c) {
            return std::isalpha(static_cast<unsigned char>(c)) != 0;
        }

        bool is_valid_word(const std::string& w) {
            if (w.size() != static_cast<std::size_t>(kWordLength)) return false;
            for (char c : w) {
                if (!is_alpha_safe(c)) return false;
            }
            return true;
        }
    }  // namespace

    WordList::WordList(const std::string& filepath) {
        // std::ifstream opens the file in its constructor and closes it
        // in its destructor — RAII. No need for explicit close().
        std::ifstream in(filepath);
        if (!in) {
            throw std::runtime_error("could not open word file: " + filepath);
        }

        std::string line;
        while (std::getline(in, line)) {
            // Strip a trailing '\r' (handles Windows-style CRLF line endings).
            if (!line.empty() && line.back() == '\r') line.pop_back();

            // Normalize to lowercase in place.
            for (char& c : line) c = to_lower_safe(c);

            if (!is_valid_word(line)) continue;

            // insert() returns {iterator, bool}; the .second is true if
            // the element was actually inserted (not a duplicate).
            // This keeps `words_` deduped without an extra pass.
            if (lookup_.insert(line).second) {
                words_.push_back(line);
            }
        }

        if (words_.empty()) {
            throw std::runtime_error("no valid 5-letter words in " + filepath);
        }
    }

    bool WordList::contains(std::string_view word) const {
        // Note: this constructs a temporary std::string because pre-C++20
        // unordered_set doesn't support heterogeneous lookup with
        // string_view. For our scale (called once per guess), fine.
        return lookup_.find(std::string(word)) != lookup_.end();
    }

    std::string WordList::random_word(std::mt19937& rng) const {
        // `uniform_int_distribution` is inclusive on both ends.
        // size()-1 because indices are 0..size()-1.
        std::uniform_int_distribution<std::size_t> dist(0, words_.size() - 1);
        return words_[dist(rng)];
    }

}  // namespace wordle
