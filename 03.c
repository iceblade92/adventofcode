#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    
    FILE *file = fopen("input03.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    int squares = 0;
    int character;
    char input[50000];
    int i = 0;
    while ((character = fgetc(file)) != EOF) {
        if (character == '.' || character == '#' || character == '\n') {
            input[i] = (char)character;
            i++;
        }
    }
    fclose(file);
    // ignore above for now
    size_t rows = 5;
    size_t cols = 5;

    char *grid = malloc(rows * cols);
    if (grid == NULL) {
        perror("malloc");
        return 1;
    }

    const char *test_rows[] = {
        "#...#",
        ".....",
        ".....",
        ".....",
        "#...#"
    };
    
    for (size_t row = 0; row < rows; row++) {
        memcpy(grid + row * cols, test_rows[row], cols);
    }
    for (size_t row = 0; row < rows; row++) {
        for (size_t col = 0; col < cols; col++) {
            putchar(grid[row * cols + col]);
        }
        putchar('\n');
    }

    int found = 0;

    for (size_t top = 0; top < rows; top++) {
        for (size_t left = 0; left < cols; left++) {
            for (size_t bottom = top + 1; bottom < rows; bottom++) {
                for (size_t right = left + 1; right < cols; right++) {
                    if (bottom - top != right - left) {
                        continue;
                    }

                    if (grid[top * cols + left] == '#' &&
                        grid[top * cols + right] == '#' &&
                        grid[bottom * cols + left] == '#' &&
                        grid[bottom * cols + right] == '#') {
                        printf(
                            "Square found: top-left (%zu, %zu), "
                            "bottom-right (%zu, %zu)\n",
                            top, left, bottom, right
                        );
                        found = 1;
                    }
                }
            }
        }
    }

    if (!found) {
        printf("No square found.\n");
    }
    printf("Total squares found: %d\n", found);
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    free(grid);
    return 0;
}