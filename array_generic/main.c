#include <stdio.h>
#include <stdlib.h>
#include "array.h"

/**
 * @brief Demonstrates generic array storing both integers and characters
 * 
 * This example shows the power and complexity of void pointers:
 * - We can store different types in similar arrays
 * - We must allocate memory for each element
 * - We must cast when retrieving elements
 * - We must know what type was stored where
 * 
 * Notice how we create separate arrays for ints and chars to keep track
 * of types. Mixing types in one array would make retrieval very complex.
 */
int main(void) {
    Array* arrayInt = array_create(2);
    Array* arrayChar = array_create(2);
    
    int *a; 

    a = malloc(sizeof(int));
    *a = 42;
    array_set(arrayInt, 0, a);
    a = malloc(sizeof(int));
    *a = 84;
    array_set(arrayInt, 1, a);

    char *b; 

    b = malloc(sizeof(char));
    *b = 'A';
    array_set(arrayChar, 0, b);
    b = malloc(sizeof(char));
    *b = 'B';
    array_set(arrayChar, 1, b);

    for (int i = 0; i < array_size(arrayInt); i++) {
        printf("%d ", *(int*)array_get(arrayInt, i));
    }
    printf("\n");
    for (int i = 0; i < array_size(arrayChar); i++) {
        printf("%c ", *(char*)array_get(arrayChar, i));
    }
    printf("\n");

    array_destroy(arrayInt);
    array_destroy(arrayChar);

    return 0;
}
