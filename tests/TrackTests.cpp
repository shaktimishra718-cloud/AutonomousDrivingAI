
#include "raylib.h"
#include "Track.h"

#include <iostream>
#include <cstdint>

int main() {

    int passed = 0;
    int failed = 0;

    // Test 20 different track seeds
    for (std::uint32_t seed = 1; seed <= 20; seed++) {

        Track track(seed);

        if (track.IsValid()) {
            std::cout << "Seed " << seed << ": PASS\n";
            passed++;
        }
        else {
            std::cout << "Seed " << seed << ": FAIL\n";
            failed++;
        }
    }

    std::cout << "\n========== RESULTS ==========\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
