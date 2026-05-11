// Standalone test executable for the judge() function.
// Builds against Game.cpp only — no WordList, no main loop.
// Run with: make test

#include <iostream>
#include <string>
#include <string_view>

#include "Game.h"

using namespace wordle;

namespace {

    // Compress a FeedbackRow into the GYX shorthand used by the test cases.
    std::string to_code(const FeedbackRow& fb) {
        std::string out;
        out.reserve(fb.size());
        for (Feedback f : fb) {
            switch (f) {
                case Feedback::Green:  out += 'G'; break;
                case Feedback::Yellow: out += 'Y'; break;
                case Feedback::Gray:   out += '.'; break;
            }
        }
        return out;
    }

    struct Case {
        std::string_view secret;
        std::string_view guess;
        std::string_view want;
        std::string_view note;
    };

}  // namespace

int main() {
    const Case cases[] = {
        {"crane", "crane", "GGGGG", "exact match"},
        {"crane", "slate", "..G.G", "no duplicates"},
        {"alloy", "llama", "YGY..", "duplicate L in guess; only one counts"},
        {"abbey", "babes", "YYGG.", "duplicate B in both"},
        {"abide", "aaaaa", "G....", "many duplicate As in guess"},
        {"books", "ovolo", "Y.G..", "duplicate O; green consumes the budget"},
        {"geese", "eerie", "YG..G", "tricky multi-E case"},
    };

    int failures = 0;
    for (const auto& c : cases) {
        std::string got = to_code(judge(c.secret, c.guess));
        const bool ok = (got == c.want);
        std::cout << (ok ? "PASS  " : "FAIL  ")
                  << "secret=" << c.secret
                  << "  guess=" << c.guess
                  << "  want=" << c.want
                  << "  got="  << got
                  << "    (" << c.note << ")\n";
        if (!ok) ++failures;
    }

    std::cout << '\n'
              << (failures == 0
                  ? "All tests passed.\n"
                  : "Some tests failed.\n");
    return failures == 0 ? 0 : 1;
}
