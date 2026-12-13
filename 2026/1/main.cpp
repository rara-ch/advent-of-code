#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <unordered_map>

typedef struct Count {
    int id;
    int count;
    bool isNull;
} count_t;

void place_count(count_t *top_counts, int id, int count) {
    for (int i = 0; i < 3; i++) {
        count_t placedCount = top_counts[i];
        // switching > to < get the least common IDs instead of the most common
        if (placedCount.isNull || count > placedCount.count) {
            top_counts[i] = {.id=id,.count=count,.isNull=false};
            if (!placedCount.isNull) {
                place_count(top_counts, placedCount.id, placedCount.count);
            }
            break;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "No input file passed\n");
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == nullptr) {
        fprintf(stderr, "Could not read file\n");
        return EXIT_FAILURE;
    } 

    std::unordered_map<int, int> counts; 
    char buffer[8] = {};
    while (fgets(buffer, sizeof(buffer), file)) {
        if (buffer[3] == '\n') {
            buffer[3] = '\0';
        }
        int id = atoi(buffer);
        counts[id] += 1;
    }

    int hasError = ferror(file);
    fclose(file);
    if (hasError) {
        fprintf(stderr, "Could not read file\n");
        return EXIT_FAILURE;
    }

    count_t top_counts[3] = {
        {.id= 0, .count=0, .isNull=true},
        {.id= 0, .count=0, .isNull=true},
        {.id= 0, .count=0, .isNull=true},
    };
    for (const auto& [id, count] : counts) {
      place_count(top_counts, id, count);
    }

    printf("%d\n", top_counts[0].id);
    printf("%d\n", top_counts[1].id);
    printf("%d\n", top_counts[2].id);
    printf("%d\n", top_counts[0].id * top_counts[1].id * top_counts[2].id);
    return EXIT_SUCCESS;
}