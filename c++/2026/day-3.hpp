#pragma once
#include <vector>

#include "../fixedVector.hpp"
#include "../vec2.hpp"

#include "../aoc.hpp"
#include "../util.hpp"

namespace y2026::Day3 {

const auto input = aoc::getInput(2026, 3);

const int size = 141;

bool get(int x, int y) {
    return input[x + y * (size + 1)] == '#';
}

uint64_t part1() {
    int count = 0;

    fixedVector<int, size> points;

    for(int y = 0; y < size; y++) {
        points.clear();
        for(int x = 0; x < size; x++) {
            if(get(x, y)) points.push_back(x);
        }

        for(int i = 0; i < points.size(); i++) {
            auto x1 = points[i];
            for(int j = i + 1; j < points.size(); j++) {
                auto x2 = points[j];

                auto w = x2 - x1;
                if(y + w < size && get(x1, y + w) && get(x2, y + w)) {
                    count++;
                }
            }
        }
    }

    return count;
}

uint64_t part2() {
    int count = 0;

    std::vector<vec2<int>> points;
    points.reserve(1600);

    for(int y = 0; y < size; y++) {
        for(int x = 0; x < size; x++) {
            if(get(x, y)) {
                points.emplace_back(x, y);
            }
        }
    }

    for(int i = 0; i < points.size(); i++) {
        auto p1 = points[i];
        for(int j = i + 1; j < points.size(); j++) {
            auto p2 = points[j];
            if(p2.x <= p1.x) continue;

            auto d = p1 - p2;

            auto x1 = p2.x - d.y;
            auto y1 = p2.y + d.x;

            if(x1 >= 0 && x1 < size && y1 >= 0 && y1 < size && get(x1, y1)) {
                auto x2 = p1.x - d.y;
                auto y2 = p1.y + d.x;

                if(x2 >= 0 && x2 < size && y2 >= 0 && y2 < size && get(x2, y2)) {
                    count++;
                }
            }
        }
    }

    return count;
}

static auto p1 = aoc::test(part1, 2026, 3, 1, "part1");
static auto p2 = aoc::test(part2, 2026, 3, 2, "part2");

} // namespace y2026::Day3
