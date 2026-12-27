#include <stdio.h>

int main(int argc, char *argv[]) {
    // 1. Check that a filename was provided
    if (argc != 2) {
        fprintf(stderr, "usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // 2. Open the file for reading
    FILE *f = fopen(argv[1], "r");

    // 3. Check whether the file opened successfully
    if (f == NULL) {
        perror(argv[1]);
        return 1;
    }

    char line[1024];
    while(fgets(line, 1024, f)!= NULL) {
        printf("%s", line);
    }


    // 4. Close the file
    fclose(f);

    return 0;
}
