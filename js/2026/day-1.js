import { getInput, parseInt } from "../util.ts";

const input = getInput();

export function part1() {
    const map = new Map();

    for (let i = 0; i < input.length; i++) {
        const v = parseInt(input[i]);
        map.set(v, (map.get(v) ?? 0) + 1);
    }

    const top = [...map];
    top.sort((a, b) => b[1] - a[1]);

    return top[0][0] * top[1][0] * top[2][0];
}

export function part2() {
    const map = new Map();

    for (let i = 0; i < input.length; i++) {
        const v = parseInt(input[i]);
        map.set(v, (map.get(v) ?? 0) + 1);
    }

    const top = [...map];
    top.sort((a, b) => a[1] - b[1]);

    return top[0][0] * top[1][0] * top[2][0];
}

import { checkAnswers } from "../test.ts";
checkAnswers();
