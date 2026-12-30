import { getInput } from "../util.ts";

const input = getInput();

function check(code, length) {
    for (let offset = 0; offset < length; offset++) {
        let known = null;

        for (let j = offset; j < code.length; j += length) {
            const c = code[j];

            if(c == "?") continue;
            if(known == null) {
                known = c;
                continue;
            }
            if(c != known)
                return false;
        }
    }

    return true;
}

function find_len(code) {
    for (let i = 1; i <= code.length; i++) {
        if (check(code, i))
            return i;
    }

    return null;
}

export function part1() {
    let sum = 0;
    for (let i = 0; i < input.length; i++) {
        sum += find_len(input[i]);
    }
    return sum;
}

export function part2() {
    return find_len(input.join(""));
}

import { checkAnswers } from "../test.ts";
checkAnswers();
