# Advent of Code 2026 in C

My solutions to [Advent of Code 2026](https://adventofcode.com/2026).

## Build and run

```
make
./day01/day01 day01/input.txt
```

Puzzle inputs aren't included, at the request of the Advent of Code author.

## Notes

`n` is the number of input lines and `d` is the number of different IDs.

| Day | Key idea | Big-O | What I'd do differently |
|---|---|---|---|
| 1 | Store each unique ID and its frequency in an array of structs, then find the three most and least frequent | O(n × d) | Use the IDs as array indices to count directly, since their range is small |
