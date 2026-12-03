#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    
    FILE *file = fopen("input03.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    size_t rows = 0;
    size_t cols = 0;
    size_t current_cols = 0;
    int character;
    int at_line_start = 1;

    while ((character = fgetc(file)) != EOF) {
        if (character == '.' || character == '#') {
            current_cols++;
            at_line_start = 0;
        } else if (character == '\n') {
            if (current_cols > 0) {
                if (cols == 0) {
                    cols = current_cols;
                } else if (current_cols != cols) {
                    fprintf(stderr, "Error: grid rows have different widths.\n");
                    fclose(file);
                    return 1;
                }
                rows++;
                current_cols = 0;
            }
            at_line_start = 1;
        } else if (character != '\r') {
            fprintf(stderr, "Error: unexpected character in grid.\n");
            fclose(file);
            return 1;
        }
    }

    if (current_cols > 0) {
        if (cols == 0) {
            cols = current_cols;
        } else if (current_cols != cols) {
            fprintf(stderr, "Error: grid rows have different widths.\n");
            fclose(file);
            return 1;
        }
        rows++;
    }
    if (rows == 0 || cols == 0) {
        fprintf(stderr, "Error: grid is empty.\n");
        fclose(file);
        return 1;
    }
    rewind(file);



    char *grid = malloc(rows * cols);
    if (grid == NULL) {
        perror("malloc");
        fclose(file);
        return 1;
    }

    size_t position = 0;
    while ((character = fgetc(file)) != EOF) {
        if (character == '.' || character == '#') {
            grid[position] = (char)character;
            position++;
        }
    }

    fclose(file);


    for (size_t row = 0; row < rows; row++) {
        for (size_t col = 0; col < cols; col++) {
            putchar(grid[row * cols + col]);
        }
        putchar('\n');
    }

    for (size_t row = 0; row < rows; row++) {
        for (size_t col = 0; col < cols; col++) {
            putchar(grid[row * cols + col]);
        }
        putchar('\n');
    }

    int found = 0;
    /* corners in order
    c1 . . c2
     . . . .
     . . . .
    c3 . . c4
    */
    for (size_t c1 = 0; c1 < rows; c1++) {
        for (size_t c2 = 0; c2 < cols; c2++) {
            for (size_t c3 = c1 + 1; c3 < rows; c3++) {
                for (size_t c4 = c2 + 1; c4 < cols; c4++) {
                    if (c3 - c1 != c4 - c2) {
                        continue;
                    }

                    if (grid[c1 * cols + c2] == '#' &&
                        grid[c1 * cols + c4] == '#' &&
                        grid[c3 * cols + c2] == '#' &&
                        grid[c3 * cols + c4] == '#') {
                        printf(
                            "Square found corners are at c1(%zu) c2(%zu) c3(%zu) c4(%zu)\n",
                            c1, c2, c3, c4
                        );
                        found += 1;
                    }
                }
            }
        }
    }


    printf("Total squares found: %d\n", found);

    free(grid);
    return 0;
}