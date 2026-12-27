import { getInput } from "../util.ts";

const input = getInput();

export function part1() {
    const str = "roygbvroygbv";

    let dist = 0;
    let current = "r";

    for (const c of input[0]) {
        const a = str.indexOf(current);
        const b = str.indexOf(c, a + 1);

        current = c;
        dist += b - a;
    }

    return dist;
}

export function part2() {
    const counts = new Map([["r", 0], ["o", 0], ["y", 0], ["g", 0], ["b", 0], ["v", 0]]);

    for (const c of input[0]) {
        counts.set(c, counts.get(c) + 1);
    }

    let dist = 0;
    dist += counts.get("r") * 6;
    dist += 5 + (counts.get("v") - 1) * 6;
    dist += 5 + (counts.get("b") - 1) * 6;
    dist += 5 + (counts.get("g") - 1) * 6;
    dist += 5 + (counts.get("y") - 1) * 6;
    dist += 5 + (counts.get("o") - 1) * 6;

    return dist;
}

import { checkAnswers } from "../test.ts";
checkAnswers();
