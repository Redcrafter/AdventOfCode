#pragma once
#include "../aoc.hpp"
#include "../fixedVector.hpp"
#include "../grid.hpp"
#include "../matrix.hpp"
#include "../util.hpp"

namespace y2026::Day6 {

const auto input = aoc::getInput(2026, 6);

constexpr int size = 41;

typedef std::array<fixedVector<uint16_t, 4>, 2026> nodeType;

auto parseInput() {
    size_t pos = 0;
    nodeType nodes{};

    while(pos < input.size()) {
        auto id = readUInt4(input, pos) - 1; // start at 1

        while(true) {
            auto other = readUInt4(input, pos) - 1;

            nodes[id].push_back(other);
            nodes[other].push_back(id);

            if(input[pos - 1] == '\n') break;
        }
    }

    return nodes;
}

int findCorner(nodeType& nodes) {
    for(int i = 0; i < nodes.size(); i++) {
        if(nodes[i].size() == 2)
            return i;
    }
    return -1;
}

auto buildGrid() {
    auto nodes = parseInput();
    Grid<size, size, uint16_t> grid;

    auto current = findCorner(nodes);
    grid(0, 0) = current;

    // move along top edge
    for(size_t i = 1; i < size; i++) {
        auto& asd = nodes[current];
        // assert(asd.size() == 2);

        // at least on of these is an edge
        auto& a = nodes[asd[0]];
        auto& b = nodes[asd[1]];

        if(a.size() != 4) {
            a.eraseValue(current);
            current = asd[0];
        } else {
            b.eraseValue(current);
            current = asd[1];
        }
        asd.eraseValue(current);
        grid(i, 0) = current;
    }

    for(int y = 1; y < size; y++) {
        for(int x = 0; x < size; x++) {
            auto current = grid(x, y - 1);
            // assert(nodes[current].size() == 1);

            auto down = nodes[current][0];
            grid(x, y) = down;

            auto& n = nodes[down];
            n.eraseValue(current);
            if(x > 0) {
                auto left = grid(x - 1, y);
                n.eraseValue(left);
                nodes[left].eraseValue(down);
            }
        }
    }

    return grid;
}

uint64_t part1() {
    auto grid = buildGrid();
    return grid(size / 2, size / 2) + 1;
}

const std::array<mat2<int>, 8> mats{
    mat2<int>{1, 0, 0, 1},
    mat2<int>{1, 0, 0, -1},
    mat2<int>{-1, 0, 0, 1},
    mat2<int>{-1, 0, 0, -1},
    mat2<int>{0, 1, 1, 0},
    mat2<int>{0, -1, 1, 0},
    mat2<int>{0, 1, -1, 0},
    mat2<int>{0, -1, -1, 0},
};

std::string part2() {
    auto grid = buildGrid();

    vec2<int> a, b, c, d;
    for(int y = 0; y < size; y++) {
        for(int x = 0; x < size; x++) {
            auto v = grid(x, y);
            if(v == 0) a = {x, y};
            if(v == 1) b = {x, y};
            if(v == 2) c = {x, y};
            if(v == 2025) d = {x, y};
        }
    }

    for(auto& mat : mats) {
        auto p1 = mat * a;
        auto p2 = mat * b;
        auto p3 = mat * c;

        auto delta = vec2<int>{47, 30} - p1;

        if(p2 + delta == vec2<int>{29, 59} &&
           p3 + delta == vec2<int>{56, 35}) {

            auto p4 = (mat * d) + delta;
            return std::format("{},{}", p4.x, p4.y);
        }
    }

    return "";
}

static auto p1 = aoc::test(part1, 2026, 6, 1, "part1");
static auto p2 = aoc::test(part2, 2026, 6, 2, "part2");

} // namespace y2026::Day6
