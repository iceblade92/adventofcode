#include <stdio.h>
#include <stdlib.h>

struct NumMap {
    int key;
    int value;
};

void sort_map(struct NumMap map[], int map_size) {
    for (int i = 0; i < map_size - 1; i++) {
        for (int j = 0; j < map_size - i - 1; j++) {
            if (map[j].value < map[j + 1].value) {
                struct NumMap temp = map[j];
                map[j] = map[j + 1];
                map[j + 1] = temp;
            }
        }
    }
}

int main(void) {
    FILE *file = fopen("input01.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    int nums[3000];
    int size = 0;
    while (fscanf(file, "%d", &nums[size]) == 1) {
        size++;
    }
    fclose(file);

    struct NumMap map[3000];
    int map_size = 0;
    
    for (int i = 0; i < size; i++) {
        int key = nums[i];
        int inmap = 0;
        for (int j = 0; j < map_size; j++) {
            if (map[j].key == key) {
                map[j].value++;
                inmap = 1;
                break;
            }
        }
        if (!inmap) {
            map[map_size].key = key;
            map[map_size].value = 1;
            map_size++;
        }
    }
    
    printf("Map of frequent numbers top 10\n");
    sort_map(map, map_size);
    for (int i = 0; i < 10; i++) {
        printf("Key: %d, Count: %d\n", map[i].key, map[i].value);
    }
    printf("ID number elfs needed: %d\n", (map[0].key * map[1].key * map[2].key));
    printf("Last numer:         Key: %d, Count: %d\n", map[map_size - 1].key, map[map_size - 1].value);
    printf("Second last number: Key: %d, Count: %d\n", map[map_size - 2].key, map[map_size - 2].value);
    printf("Third last number:  Key: %d, Count: %d\n", map[map_size - 3].key, map[map_size - 3].value);
    printf("ID number elfs needed for part 2: %d\n", (map[map_size - 1].key * map[map_size - 2].key * map[map_size - 3].key));
    return 0;
}