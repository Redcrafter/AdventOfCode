#pragma once
#include <vector>

#include "../aoc.hpp"
#include "../util.hpp"

namespace y2026::Day5 {

const auto input = aoc::getInput(2026, 5);

int oct(int val) {
    int res = 0;
    int mul = 1;
    while(val > 0) {
        res += (val % 8) * mul;
        mul *= 10;
        val /= 8;
    }
    return res;
}

int replace(int val, int a, int b) {
    if(val == 0 && a == 0) return b;

    int res = 0;
    int mul = 1;
    while(val > 0) {
        int d = val % 10;
        if(d == a) {
            res += b * mul;
        } else {
            res += d * mul;
        }
        val /= 10;
        mul *= 10;
    }
    return res;
}

std::vector<std::tuple<int, int, int>> parseButtons() {
    std::vector<std::tuple<int, int, int>> buttons;

    size_t pos = 0;
    while(pos < input.size()) {
        if(input[pos + 1] == '*') {
            auto n = input[pos + 2] - '0';
            buttons.emplace_back(0, n, 0);
            pos += 5;
        } else if(input[pos + 1] == '/') {
            auto n = input[pos + 2] - '0';
            buttons.emplace_back(1, n, 0);
            pos += 5;
        } else if(input[pos + 2] == '-') {
            auto a = input[pos + 1] - '0';
            auto b = input[pos + 4] - '0';
            buttons.emplace_back(2, a, b);
            pos += 7;
        } else if(input[pos + 1] == 'o') {
            buttons.emplace_back(3, 0, 0);
            pos += 6;
        } else if(input[pos + 1] == 'b') {
            buttons.emplace_back(4, 0, 0);
            pos += 7;
        } else {
            auto n = input[pos + 1] - '0';
            buttons.emplace_back(5, n, 0);
            pos += 4;
        }
    }

    return buttons;
}

int apply(int val, std::tuple<int, int, int> tup) {
    auto [op, a, b] = tup;

    switch(op) {
        case 0: return val * a;            // [*A]
        case 1: return val / a;            // [/A]
        case 2: return replace(val, a, b); // [A->B]
        case 3: return oct(val);           // [oct]
        case 4: return val / 10;           // [bksp]
        case 5: return val * 10 + a;       // [A]
    }
    std::unreachable();
}

uint64_t part1() {
    auto buttons = parseButtons();

    int sum = 0;

    std::array<bool, 10000> seen{};

    for(auto& b1 : buttons) {
        auto n1 = apply(0, b1);
        if(!seen[n1]) sum += n1;
        seen[n1] = true;
        for(auto& b2 : buttons) {
            auto n2 = apply(n1, b2);
            if(!seen[n2]) sum += n2;
            seen[n2] = true;

            for(auto& b3 : buttons) {
                auto n3 = apply(n2, b3);
                if(!seen[n3]) sum += n3;
                seen[n3] = true;
            }
        }
    }

    return sum;
}

uint64_t part2() {
    auto buttons = parseButtons();

    uint64_t sum = 0;

    std::array<bool, 10000> seen{};
    std::vector<int> queue;
    queue.push_back(0);
    while(!queue.empty()) {
        auto n = queue.back();
        queue.pop_back();

        for(auto& b : buttons) {
            auto n1 = apply(n, b);
            if(n1 < 10000 && !seen[n1]) {
                seen[n1] = true;
                queue.push_back(n1);
                sum += n1;
            }
        }
    }

    return sum;
}

static auto p1 = aoc::test(part1, 2026, 5, 1, "part1");
static auto p2 = aoc::test(part2, 2026, 5, 2, "part2");

} // namespace y2026::Day5
