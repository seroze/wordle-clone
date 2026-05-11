#pragma once

#include <random>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace wordle {

    // Loads a list of valid 5-letter words from a file and exposes:
    //   - random selection of a secret
    //   - fast membership test for validating guesses
    //
    // The two data structures (vector + set) trade a little extra memory
    // for O(1) random access AND O(1) lookup. They store the same words.
    class WordList {
    public:
        // Throws std::runtime_error if the file is missing or has no
        // valid 5-letter words. RAII: the ifstream closes itself.
        explicit WordList(const std::string& filepath);

        bool contains(std::string_view word) const;

        // RNG is passed in (not owned) so the caller controls seeding —
        // makes it possible to run deterministic tests later.
        std::string random_word(std::mt19937& rng) const;

        std::size_t size() const { return words_.size(); }

    private:
        std::vector<std::string> words_;
        std::unordered_set<std::string> lookup_;
    };

}  // namespace wordle
