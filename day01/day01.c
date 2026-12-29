#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_ENTRIES 1000

struct Entry {
    int id;
    int count;
};

void AddId(struct Entry entries[], int *size, int id);

int main(int argc, char *argv[]) {
    struct Entry entries[MAX_ENTRIES];
    int size = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");

    if (f == NULL) {
        perror(argv[1]);
        return 1;
    }

    // Build frequency table
    char line[1024];

    while (fgets(line, sizeof(line), f) != NULL) {
        int number = atoi(line);
        AddId(entries, &size, number);
    }

    fclose(f);

    // Part 1: Find the three most frequent IDs
    struct Entry first = {0, 0};
    struct Entry second = {0, 0};
    struct Entry third = {0, 0};

    for (int i = 0; i < size; i++) {
        if (entries[i].count > first.count) {
            third = second;
            second = first;
            first = entries[i];
        } else if (entries[i].count > second.count) {
            third = second;
            second = entries[i];
        } else if (entries[i].count > third.count) {
            third = entries[i];
        }
    }

    long long result = (long long)first.id * second.id * third.id;
    printf("%lld\n", result);

    // Part 2: Find the three least frequent IDs
    struct Entry third_last = {0, INT_MAX};
    struct Entry second_last = {0, INT_MAX};
    struct Entry last = {0, INT_MAX};

    for (int i = 0; i < size; i++) {
        if (entries[i].count < last.count) {
            third_last = second_last;
            second_last = last;
            last = entries[i];
        } else if (entries[i].count < second_last.count) {
            third_last = second_last;
            second_last = entries[i];
        } else if (entries[i].count < third_last.count) {
            third_last = entries[i];
        }
    }

    long long result2 = (long long)third_last.id * second_last.id * last.id;
    printf("%lld\n", result2);

    return 0;
}

// Insert a new ID or increment its existing frequency
void AddId(struct Entry entries[], int *size, int id) {
    for (int i = 0; i < *size; i++) {
        if (entries[i].id == id) {
            entries[i].count++;
            return;
        }
    }

    entries[*size].id = id;
    entries[*size].count = 1;
    (*size)++;
}
