#pragma once
#include <array>

#include "../aoc.hpp"
#include "../util.hpp"

namespace y2026::Day2 {

const auto input = aoc::getInput(2026, 2);

std::array<uint8_t, 32> ind{0, 4, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 5, 0, 0, 2, 0};

int asd(char a, char b) {
    auto s = ((ind[b - 'a'] - ind[a - 'a']) + 6) % 6;

    if(s == 0) return 6;
    else return s;
}

uint64_t part1() {
    int dist = asd('r', input[0]);

    for(size_t pos = 1; pos < input.size() - 1; pos++) {
        dist += asd(input[pos - 1], input[pos]);
    }

    return dist;
}

uint64_t part2() {
    // 1 extra char for \n
    return (input.size() - 1) * 6 - 5;
}

static auto p1 = aoc::test(part1, 2026, 2, 1, "part1");
static auto p2 = aoc::test(part2, 2026, 2, 2, "part2");

} // namespace y2026::Day2
