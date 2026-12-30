#pragma once
#include <vector>

#include "../aoc.hpp"
#include "../util.hpp"

namespace y2026::Day4 {

const auto input = aoc::getInput(2026, 4);

bool check(std::string_view code, int length) {
    for(int offset = 0; offset < length; offset++) {
        char known;

        int pos = offset;
        while(pos < code.size()) {
            auto c = code[pos];
            pos += length;
            if(c != '?') {
                known = c;
                break;
            }
        }

        while(pos < code.size()) {
            auto c = code[pos];
            pos += length;
            if(c != '?' && c != known)
                return false;
        }
    }

    return true;
}

int find_len(std::string_view code) {
    for(int i = 1; i <= code.size(); i++) {
        if(check(code, i))
            return i;
    }
    return 1;
}

uint64_t part1() {
    int sum = 0;
    for(size_t pos = 0; pos < input.size();) {
        auto end = input.find_first_of('\n', pos);
        sum += find_len(input.substr(pos, end - pos));
        pos = end + 1;
    }
    return sum;
}

uint64_t part2() {
    std::vector<char> asdf;
    asdf.reserve(input.size());
    for(auto& c : input) {
        if(c != '\n') asdf.push_back(c);
    }
    return find_len(std::string_view(asdf));
}

static auto p1 = aoc::test(part1, 2026, 4, 1, "part1");
static auto p2 = aoc::test(part2, 2026, 4, 2, "part2");

} // namespace y2026::Day4
