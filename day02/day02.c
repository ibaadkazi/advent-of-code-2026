#include <stdio.h>

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");

    if (f == NULL) {
        perror(argv[1]);
        return 1;
    }

    int counts[6] = {0};
    int position1 = 0;
    int total1 = 0;
    int c;

    while ((c = fgetc(f)) != EOF) {

        int target = 0;

        if (c == 'r') {
            target = 0;
        } else if (c == 'o') {
            target = 1;
        } else if (c == 'y') {
            target = 2;
        } else if (c == 'g') {
            target = 3;
        } else if (c == 'b') {
            target = 4;
        } else if (c == 'v') {
            target = 5;
        } else {
            continue;
        }

        // Count each colour for Part 2
        counts[target]++;

        // Part 1: follow the program in its original order
        int distance = 0;

        while (position1 != target) {
            position1++;

            if (position1 == 6) {
                position1 = 0;
            }

            distance++;
        }

        if (distance == 0) {
            distance = 6;
        }

        total1 += distance;
    }

    fclose(f);

    // Part 2: maximum distance, using all of one colour before moving on
    int position2 = 0;
    int total2 = 0;

    // Start on red, so use up all the reds first
    total2 += counts[0] * 6;

    // Then the remaining colours: v, b, g, y, o
    for (int i = 5; i >= 1; i--) {

        if (counts[i] > 0) {

            int distance = 0;

            while (position2 != i) {
                position2++;

                if (position2 == 6) {
                    position2 = 0;
                }

                distance++;
            }

            total2 += distance;

            // Each extra one of the same colour takes 6 steps
            total2 += (counts[i] - 1) * 6;
        }
    }

    printf("Part 1: %d\n", total1);
    printf("Part 2: %d\n", total2);

    return 0;
}
