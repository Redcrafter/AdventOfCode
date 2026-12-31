import { getInput, sum } from "../util.ts";

const input = getInput();

function parseButtons() {
    const buttons = [];

    for (const item of input[0].split(" ")) {
        if (item[1] == "*") {
            const n = parseInt(item[2]);
            buttons.push((x) => x * n);
        } else if (item[1] == "/") {
            const n = parseInt(item[2]);
            buttons.push((x) => Math.floor(x / n));
        } else if (item[2] == "-") {
            const a = item[1];
            const b = item[4];
            buttons.push((x) => parseInt(x.toString().replaceAll(a, b)));
        } else if (item[1] == "o") {
            buttons.push((x) => parseInt(x.toString(8)));
        } else if (item[1] == "b") {
            buttons.push((x) => Math.floor(x / 10));
        } else {
            const n = parseInt(item[1]);
            buttons.push((x) => x * 10 + n);
        }
    }

    return buttons;
}

export function part1() {
    const buttons = parseButtons();

    const seen = new Set();
    seen.add(0);
    for (const b1 of buttons) {
        const n1 = b1(0);
        seen.add(n1);
        for (const b2 of buttons) {
            const n2 = b2(n1);
            seen.add(n2);
            for (const b3 of buttons) {
                const n3 = b3(n2);
                seen.add(n3);
            }
        }
    }

    return sum(seen);
}

export function part2() {
    const buttons = parseButtons();

    const seen = new Set();
    const queue = [0];
    while (queue.length > 0) {
        const n = queue.pop();

        for (const b of buttons) {
            const n1 = b(n);
            if (n1 < 10000 && !seen.has(n1)) {
                seen.add(n1);
                queue.push(n1);
            }

        }
    }

    return sum(seen);
}

import { checkAnswers } from "../test.ts";
checkAnswers();
