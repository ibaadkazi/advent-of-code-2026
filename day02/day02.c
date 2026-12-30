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

    int position = 0;
    int total_dist = 0;
    int c;

    while ((c = fgetc(f)) != EOF) {

        int target = 0;

        if (c == '\n') {
            continue;
        }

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



        int distance = 0;

        while (position != target) {
            position++;

            if (position == 6) {
                position = 0;
            }

            distance++;
        }

        if (distance == 0) {
            distance = 6;
        }

        total_dist += distance;


    }

    printf("%d\n", total_dist);

    fclose(f);

    return 0;
}
