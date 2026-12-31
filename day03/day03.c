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

    // Part 1: Count grid-aligned squares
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

    count = 0;

    // Part 2: Count squares of all orientations
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {

            if (arr[i][j] == '#') {

                for (int k = 0; k < num_rows; k++) {
                    for (int l = 0; l < num_cols; l++) {

                        if (arr[k][l] == '#') {

                            // Skip identical trees
                            if (i == k && j == l) {
                                continue;
                            }

                            // Calculate displacement
                            int dr = k - i;
                            int dc = l - j;

                            // Calculate remaining corners
                            int c_row = i + dc;
                            int c_col = j - dr;

                            int d_row = k + dc;
                            int d_col = l - dr;

                            // Check boundaries
                            if (c_row < 0 || c_row >= num_rows ||
                                c_col < 0 || c_col >= num_cols ||
                                d_row < 0 || d_row >= num_rows ||
                                d_col < 0 || d_col >= num_cols) {
                                continue;
                            }

                            // Check remaining corners
                            if (arr[c_row][c_col] == '#' &&
                                arr[d_row][d_col] == '#') {
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }

    // Each square is counted four times
    count /= 4;

    printf("Part 2: %lld\n", count);

    fclose(f);

    return 0;
}
