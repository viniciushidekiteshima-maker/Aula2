
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Demonstrates void pointer usage with different data types
 * 
 * This is a foundational example showing how void* works in C:
 * 1. A void* can point to any type of data
 * 2. You must cast it back to the correct type to dereference it
 * 3. Casting to the wrong type causes undefined behavior
 * 
 * This is the basis for generic programming in C (used in qsort, bsearch, etc.)
 */
int main(void) {
    void* ptr;

    int* int_ptr = malloc(sizeof(int));
    char* char_ptr = malloc(sizeof(char));
    double* double_ptr = malloc(sizeof(double));

    *int_ptr = 42;
    *char_ptr = 'A';
    *double_ptr = 3.14;

    ptr = int_ptr;
    printf("int: %d\n", *(int*)ptr);
    ptr = char_ptr;
    printf("char: %c\n", *(char*)ptr);
    ptr = double_ptr;
    printf("double: %f\n", *(double*)ptr);

    free(int_ptr);
    free(char_ptr);
    free(double_ptr);
    return 0;
}
