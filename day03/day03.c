#include <stdio.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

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

    static char arr[MAX_ROWS][MAX_COLS + 1];
    int num_rows = 0;
    int num_cols = 0;
    long long count = 0;
    char line[MAX_COLS + 3];

    // Read the input grid
    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';

        int len = strlen(line);

        if (len == 0) {
            continue;
        }

        if (num_rows == 0) {
            num_cols = len;
        }

        if (num_rows >= MAX_ROWS || len > MAX_COLS || len != num_cols) {
            fprintf(stderr, "Invalid grid dimensions\n");
            fclose(f);
            return 1;
        }

        strcpy(arr[num_rows], line);
        num_rows++;
    }

    // Count all grid-aligned squares
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            if (arr[i][j] == '#') {
                for (int d = 1; i + d < num_rows && j + d < num_cols; d++) {
                    if (arr[i + d][j + d] == '#' &&
                        arr[i + d][j] == '#' &&
                        arr[i][j + d] == '#') {
                        count++;
                    }
                }
            }
        }
    }

    printf("Part 1: %lld\n", count);

    fclose(f);

    return 0;
}
