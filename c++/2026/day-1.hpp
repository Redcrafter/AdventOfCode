#pragma once
#include <array>
#include <cmath>
#include <print>

#include "../aoc.hpp"
#include "../util.hpp"

namespace y2026::Day1 {

const auto input = aoc::getInput(2026, 1);

uint64_t part1() {
    std::array<uint8_t, 1000> map{};

    for(size_t pos = 0; pos < input.size(); pos += 4) {
        map[readExactInt<int, 3>(input.substr(pos))]++;
    }

    int a = 0, b = 0, c = 0;
    for(size_t i = 0; i < map.size(); i++) {
        auto v = map[i];

        if(v >= map[a]) {
            c = b;
            b = a;
            a = i;
        } else if(v >= map[b]) {
            c = b;
            b = i;
        } else if(v >= map[c]) {
            c = i;
        }
    }

    return a * b * c;
}

uint64_t part2() {
    std::array<uint8_t, 1000> map{};

    for(size_t pos = 0; pos < input.size(); pos += 4) {
        map[readExactInt<int, 3>(input.substr(pos))]++;
    }

    int a = 0, b = 0, c = 0;
    uint8_t av = 255, bv = 255, cv = 255;
    for(size_t i = 0; i < map.size(); i++) {
        auto v = map[i];
        if(v == 0) continue;

        if(v <= av) {
            c = b;
            b = a;
            a = i;

            cv = bv;
            bv = av;
            av = v;
        } else if(v <= bv) {
            c = b;
            b = i;

            cv = bv;
            bv = v;
        } else if(v <= cv) {
            c = i;
            cv = v;
        }
    }

    return a * b * c;
}

static auto p1 = aoc::test(part1, 2026, 1, 1, "part1");
static auto p2 = aoc::test(part2, 2026, 1, 2, "part2");

} // namespace y2026::Day1
