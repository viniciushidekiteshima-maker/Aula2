#include <stdio.h>
#include <stdlib.h>
#include "array.h"

/**
 * GENERIC ARRAY ADT USING VOID POINTERS
 * ======================================
 * 
 * This demonstrates GENERIC PROGRAMMING in C. By using void* directly,
 * we can store ANY type of data in the same array structure. This is more
 * flexible than using typedef (which works for only one type at a time).
 * 
 * Trade-offs:
 * PROS: Can store any type, even mix types in same array
 * CONS: Lose type safety, must cast when retrieving, more complex memory management
 * 
 * Users must:
 * - Allocate memory for each element before storing
 * - Cast back to correct type when retrieving
 * - Manage element memory (array_destroy frees them)
 */

/**
 * @brief Internal structure storing void pointers
 * 
 * This is similar to other array implementations, but stores void* instead
 * of a concrete type. Each void* is a pointer to user data.
 */
struct Array {
  void** array; // array of void pointers
  int size;
};

/**
 * @brief Creates a new array with the specified size
 * 
 * Allocates space for 'size' void pointers. Each pointer will point to
 * user-allocated data. The array itself doesn't know or care what type
 * of data is being stored.
 * 
 * @param size Number of element pointers the array will hold
 * @return Pointer to the newly created array
 */
Array* array_create(int size) {
  Array* array = malloc(sizeof(Array));
  array->array = malloc(sizeof(void*) * size);
  array->size = size;
  return array;
}

/**
 * @brief Destroys the array and frees all stored elements
 * 
 * IMPORTANT: This function frees BOTH the elements AND the array.
 * It assumes all elements were dynamically allocated with malloc.
 * This is a design decision - the array takes ownership of the data.
 * 
 * @param array The array to destroy
 */
void array_destroy(Array* array) {
  // Free each element first (assumes all were malloc'd)
  for (int i = 0; i < array->size; i++) {
    free(array->array[i]);  // Free the user data
  }
  // Then free the array of pointers
  free(array->array);
  // Finally free the array structure
  free(array);
}

/**
 * @brief Gets the element pointer at the specified index
 * 
 * Returns a void* which must be cast back to the correct type by the user.
 * Example: int* value = (int*)array_get(arr, 0);
 * 
 * The user is responsible for knowing what type was stored at each position.
 * In production code, this should also validate that index is within bounds (0 <= index < size).
 * 
 * @param array The array to access
 * @param index The index to read from (0-based)
 * @return The void pointer at the given index (must be cast to use)
 */
void* array_get(Array* array, int index) {
  return array->array[index];
}

/**
 * @brief Sets the element pointer at the specified index
 * 
 * Stores a void pointer in the array. The pointer should point to
 * dynamically allocated memory since array_destroy will free it.
 * In production code, this should also validate that index is within 
 * bounds (0 <= index < size) to prevent invalid memory access.
 * 
 * Example: 
 *   int* p = malloc(sizeof(int));
 *   *p = 42;
 *   array_set(arr, 0, p);
 * 
 * @param array The array to modify
 * @param index The index to write to
 * @param value The void pointer to store (usually from malloc)
 */
void array_set(Array* array, int index, void* value) {
  array->array[index] = value;
}

/**
 * @brief Returns the size of the array
 * 
 * @param array The array to query
 * @return The number of elements in the array
 */
int array_size(Array* array) {
  return array->size;
}
