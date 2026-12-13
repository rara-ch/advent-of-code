#include <cstdlib>
#include <cstdio>
#include <cstring>

const char PATTERN[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

int mathematical_modulo(int value, int modulo) {
    return ((value % modulo) + modulo) % modulo;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "No file input argument added\n");
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == nullptr) {
        fprintf(stderr, "Could not read file");
        return EXIT_FAILURE;
    }

    int localI = 0;
    int totalDistance = 0;
    char buffer[2048] = {};
    while (fgets(buffer, sizeof(buffer), file)) {
        for (size_t globalI = 0; globalI < strlen(buffer); globalI++) {
            if (buffer[globalI] == PATTERN[localI]) {
                totalDistance += 6;
            }

            for (int j = 0; j < 6; j++) {
                if (PATTERN[j] == buffer[globalI]) {
                    totalDistance += mathematical_modulo(j - localI, 6);
                    localI = j;
                    break;
                }
            }
        }      
    }

    int hasError = ferror(file);
    fclose(file);
    if (hasError) {
        fprintf(stderr, "Could not read file");
        return EXIT_FAILURE;
    }

    printf("Output: %d\n", totalDistance);
    return EXIT_SUCCESS;
}