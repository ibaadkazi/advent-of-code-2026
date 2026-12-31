# Advent of Code 2026 in C

My solutions to [Advent of Code 2026](https://adventofcode.com/2026).

## Build and run

```
make
./day01/day01 day01/input.txt
```

Swap in any other day's number to run that day. Puzzle inputs aren't included, at the request of the Advent of Code author.

## Notes

`n` is the size of the input (lines for Day 1, letters for Day 2, side length of the grid for Day 3) and `d` is the number of different IDs.

| Day | Key idea | Big-O | What I'd do differently |
|---|---|---|---|
| 1 | Store each unique ID and its frequency in an array of structs, then find the three most and least frequent | O(n × d) | Use the IDs as array indices to count directly, since their range is small |
| 2 | Sum the forward distance between colours. For the maximum, count each colour and use up all of one before jumping to the furthest one left (r, v, b, g, y, o) | O(n) | Use modulo for the circular distance instead of stepping through each position |
| 3 | Part 1: try every top-left corner and size. Part 2: treat each pair of trees as one side, work out the other two corners from the difference in their coordinates, then divide by 4 because each square is found four times | Part 1: O(n³), Part 2: O(n⁴) | Find each square once instead of four times |
