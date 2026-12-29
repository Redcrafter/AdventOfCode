import { getInput } from "../util.ts";

const input = getInput();

export function part1() {
    let count = 0;

    const height = input.length;
    const width = input[0].length;

    for (let y = 0; y < height; y++) {
        for (let x1 = 0; x1 < width; x1++) {
            if (input[y][x1] == '.') continue;

            for (let x2 = x1 + 1; x2 < width; x2++) {
                if (input[y][x2] == '.') continue;

                const w = x2 - x1;

                if (y + w < height && input[y + w][x1] == "#" && input[y + w][x2] == "#") {
                    count++;
                }
            }

        }
    }

    return count;
}

export function part2() {

    let count = 0;

    const height = input.length;
    const width = input[0].length;
    const points = [];

    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            if (input[y][x] == "#")
                points.push([x, y]);
        }
    }

    for (const p1 of points) {
        for (const p2 of points) {
            if (p1 == p2) continue;

            const dx = p1[0] - p2[0];
            const dy = p1[1] - p2[1];

            const x1 = p2[0] - dy;
            const y1 = p2[1] + dx;

            if (x1 >= 0 && x1 < width && y1 >= 0 && y1 < height && input[y1][x1] == "#") {
                const x2 = p1[0] - dy;
                const y2 = p1[1] + dx;

                if (x2 >= 0 && x2 < width && y2 >= 0 && y2 < height && input[y2][x2] == "#") {
                    count++;
                }
            }
        }
    }

    return count / 4;
}

import { checkAnswers } from "../test.ts";
checkAnswers();
