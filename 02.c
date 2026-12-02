#include<stdio.h>

int main(void) {
    FILE *file = fopen("input02.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    char input[1000];
    int size = 0;
    int character;
    int counts[6] = {0}; //r[0] o[1] y[2] g[3] b[4] v[5]

    while ((character = fgetc(file)) != EOF) {
        switch (character) {
            case 'r':
                input[size++] = 'r';
                counts[0]++;
                break;
            case 'o':
                input[size++] = 'o';
                counts[1]++;
                break;
            case 'y':
                input[size++] = 'y';
                counts[2]++;
                break;
            case 'g':
                input[size++] = 'g';
                counts[3]++;
                break;
            case 'b':
                input[size++] = 'b';
                counts[4]++;
                break;
            case 'v':
                input[size++] = 'v';
                counts[5]++;
                break;
        }
    }
    fclose(file);
    printf("Size: %d\n", size);


    printf("Letter counts R:%d O:%d Y:%d G:%d B:%d V:%d\n", counts[0], counts[1], counts[2], counts[3], counts[4], counts[5]);
    int originalPosition = 0;
    int originalDistance = 0;
    for (int i = 0; i < size; i++) {
        int color;

        switch (input[i]) {
            case 'r':
                color = 0;
                break;
            case 'o':
                color = 1;
                break;
            case 'y':
                color = 2;
                break;
            case 'g':
                color = 3;
                break;
            case 'b':
                color = 4;
                break;
            case 'v':
                color = 5;
                break;
        }

        int move = (color - originalPosition + 6) % 6;
        if (move == 0) {
            move = 6;
        }

        originalDistance += move;
        originalPosition = color;
    }

    int position = 0;
    int totalDistance = 0;
    int instructionsLeft = size;
    char pattern[] = "roygbv";

    while (instructionsLeft > 0) {
        int bestColor = -1;
        int bestDistance = 0;

        for (int color = 0; color < 6; color++) {
            if (counts[color] > 0) {
                int move = (color - position + 6) % 6;
                if (move == 0) {
                    move = 6;
                }
                

                if (move > bestDistance) {
                    bestDistance = move;
                    bestColor = color;
                }
            }
        }

        totalDistance += bestDistance;
        position = bestColor;
        counts[bestColor]--;
        instructionsLeft--;
    }

    printf("Distance taken by robot with out inprovment: %d\n", originalDistance);    
    printf("Long Distance robot could take: %d\n", totalDistance);
    return 0;
}