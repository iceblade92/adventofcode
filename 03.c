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
    char input[10000];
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
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    free(grid);
    return 0;
}