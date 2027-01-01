import { getInput } from "../util.ts";

const input = getInput();

function buildGrid() {
    const map = new Map();

    function connect(a, b) {
        let am = map.get(a);
        if (!am) {
            am = new Set();
            map.set(a, am);
        }
        am.add(b);

        let bm = map.get(b);
        if (!bm) {
            bm = new Set();
            map.set(b, bm);
        }
        bm.add(a);
    }

    for (const line of input) {
        let [id, others] = line.split("-");
        id = parseInt(id);
        others = others.split(",").map(x => parseInt(x));

        for (const item of others) {
            connect(id, item);
        }
    }

    const flat = [...map];
    flat.sort((a, b) => a[1].size - b[1].size);

    // chose random edge
    const start = flat[0];

    let current = start[0];
    let [right, _] = start[1];

    const grid = [];

    map.get(current).delete(right);
    let row = [];

    // contsruct top row
    while (true) {
        row.push(current);

        const rm = map.get(right);
        rm.delete(current);
        if (rm.size == 1) { // hit another edge
            row.push(right);
            break;
        }
        const [a, b] = rm;
        current = right;
        if (map.get(a).size == 3) {
            right = a;
        } else {
            right = b;
        }
        rm.delete(right);
    }
    grid.push(row);
    row = [];

    while (true) {
        let prev = null;
        let prevM = null;
        for (const item of grid[grid.length - 1]) {
            const asdf = map.get(item);
            if (asdf.size == 0) {
                return grid;
            }
            const down = [...asdf][0];
            row.push(down);

            const dm = map.get(down);
            dm.delete(item);

            if (prev) {
                dm.delete(prev);
                prevM.delete(down);
            }

            prev = down;
            prevM = dm;
        }
        grid.push(row);
        row = [];
    }
}

export function part1() {
    const grid = buildGrid();
    const row = grid[Math.floor(grid.length / 2)];
    return row[Math.floor(row.length / 2)];
}

export function part2() {
    const grid = buildGrid();

    const asd = [];
    for (let y = 0; y < 41; y++) {
        for (let x = 0; x < 41; x++) {
            const el = grid[y][x];
            asd[el] = [x, y];
        }
    }

    const mats = [[
        [1, 0],
        [0, 1]
    ], [
        [1, 0],
        [0, -1]
    ], [
        [-1, 0],
        [0, 1]
    ], [
        [-1, 0],
        [0, -1]
    ], [
        [0, 1],
        [1, 0]
    ], [
        [0, -1],
        [1, 0]
    ], [
        [0, 1],
        [-1, 0]
    ], [
        [0, -1],
        [-1, 0]
    ]];

    function mul(mat, p) {
        return [
            mat[0][0] * p[0] + mat[0][1] * p[1],
            mat[1][0] * p[0] + mat[1][1] * p[1]
        ];
    }

    for (const mat of mats) {
        const p1 = mul(mat, asd[1]);
        const p2 = mul(mat, asd[2]);
        const p3 = mul(mat, asd[3]);

        // 47,30
        const dx = 47 - p1[0];
        const dy = 30 - p1[1];

        if (p2[0] + dx == 29 && p2[1] + dy == 59 &&
            p3[0] + dx == 56 && p3[1] + dy == 35) {
            const p4 = mul(mat, asd[2026]);

            return `${p4[0] + dx},${p4[1] + dy}`;
        }
    }
}

import { checkAnswers } from "../test.ts";
checkAnswers();
