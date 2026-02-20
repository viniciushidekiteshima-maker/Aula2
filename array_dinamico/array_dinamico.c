#include <stdio.h>
#include <stdlib.h>

#include "array_dinamico.h"

/**
 * DYNAMIC ARRAY ADT (Abstract Data Type)
 * =====================================
 * 
 * This ADT implements a dynamic array that automatically grows when needed,
 * solving the limitation of fixed-size arrays. When the array is full and
 * a new element is added, the capacity doubles automatically.
 * 
 * Key concepts:
 * - Amortized O(1) append: most additions are O(1), occasional resizing is O(n)
 * - Memory efficiency: grows only when needed, not all at once
 * - Encapsulation: internal structure is hidden from users
 */

/**
 * @brief Initial capacity for a newly created dynamic array
 * 
 * Starting with 10 avoids immediate resizing for small arrays while not
 * wasting too much memory. This is a balance between memory and performance.
 */
#define INITIAL_CAPACITY 10

/**
 * @brief Internal structure of the dynamic array
 * 
 * Uses opaque pointer concept to enforce encapsulation. 
 * 
 * Fields:
 * - array: pointer to dynamically allocated memory for elements
 * - size: number of elements currently stored (0 to capacity)
 * - capacity: total space allocated (always >= size)
 */
struct ArrayDinamico {
  Element *array;
  int size;
  int capacity;
};

/**
 * @brief Resizes the array to the new capacity (private function)
 * 
 * This is a PRIVATE function (not declared in .h file) because users
 * should never need to call it directly. It's an implementation detail.
 * Uses realloc() which efficiently:
 * 1. Allocates new memory of the requested size
 * 2. Copies existing data to new location
 * 3. Frees the old memory
 * 
 * @param array The array to resize
 * @param new_capacity The new capacity (should be > current size)
 */
void array_dinamico_resize(ArrayDinamico* array, int new_capacity);

/**
 * @brief Creates a new dynamic array with initial capacity
 * 
 * Allocates memory for both the ArrayDinamico structure and the internal
 * array. Starts with INITIAL_CAPACITY elements to avoid immediate resizing.
 * The size is set to 0 because the array starts empty.
 * 
 * @return Pointer to the newly created dynamic array, or NULL if allocation fails
 */
ArrayDinamico* array_dinamico_create(void) {
  ArrayDinamico* array = malloc(sizeof(ArrayDinamico));
  
  array->array = malloc(sizeof(Element) * INITIAL_CAPACITY);
  array->size = 0;
  array->capacity = INITIAL_CAPACITY;
  
  return array;
}

/**
 * @brief Frees all memory used by the dynamic array
 * 
 * IMPORTANT: Must free in the correct order - first the internal array,
 * then the structure itself. This prevents memory leaks. Always call this
 * when done with a dynamic array to avoid memory leaks.
 * 
 * @param array The array to destroy
 */
void array_dinamico_destroy(ArrayDinamico* array) {
  free(array->array);
  free(array);
}

/**
 * @brief Prints all elements in the array
 * 
 * Iterates from 0 to size-1 (not capacity) because we only want to print
 * the elements that were actually added. Uses the element abstraction
 * (print_element) so the printing logic is independent of the element type.
 * 
 * @param array The array to print
 */
void array_dinamico_print(ArrayDinamico* array) {
  for (int i = 0; i < array->size; i++) {
    print_element(array->array[i]);
    printf(" ");
  }
  printf("\n");
}

/**
 * @brief Gets the element at the specified index
 * 
 * Provides read access to elements. In a production implementation, this
 * should validate that index is within bounds (0 <= index < size) to
 * prevent accessing invalid memory.
 * 
 * @param array The array to access
 * @param index The index to read from (0-based)
 * @return The element at the given index
 */
Element array_dinamico_get(ArrayDinamico* array, int index) {
  return array->array[index];
}

/**
 * @brief Sets the element at the specified index
 * 
 * Provides write access to existing positions. Note: this function is for
 * modifying existing elements, not adding new ones. Use array_dinamico_add
 * to append new elements to the end.
 * In production code, this should also validate that index is within bounds (0 <= index < size).
 * 
 * @param array The array to modify
 * @param index The index to write to (must be < size)
 * @param value The value to store
 */
void array_dinamico_set(ArrayDinamico* array, int index, Element value) {
  array->array[index] = value;
}

/**
 * @brief Appends an element to the end of the array, resizing if needed
 * 
 * This is the key operation of a dynamic array. If size equals capacity,
 * the array automatically doubles its capacity before adding the element.
 * This doubling strategy ensures:
 * - Amortized O(1) time: most additions are fast, occasional resize is slow
 * - Good space utilization: grows by 2x, not wastefully large
 * 
 * @param array The array to modify
 * @param value The value to append
 */
void array_dinamico_add(ArrayDinamico* array, Element value) {
  if (array->size == array->capacity) {
    array_dinamico_resize(array, array->capacity * 2);
  }
  array->array[array->size] = value;
  array->size++;
}

void array_dinamico_resize(ArrayDinamico* array, int new_capacity) {
  // realloc() tries to resize in-place, or allocates new memory and copies
  Element *new_array = realloc(array->array, sizeof(Element) * new_capacity);
  
  // Always check if realloc succeeded (returns NULL on failure)
  if (new_array != NULL) {
    // Update pointer to new location and capacity
    array->array = new_array;
    array->capacity = new_capacity;
  }
  // Note: If realloc fails, we keep the old array (graceful degradation)
}

/**
 * @brief Returns the number of elements in the array
 * 
 * Returns the count of elements actually added, not the capacity.
 * Example: if you add 5 elements to an array with capacity 10,
 * this returns 5, not 10.
 * 
 * @param array The array to query
 * @return The number of elements currently stored
 */
int array_dinamico_size(ArrayDinamico* array) {
  return array->size;
}

/**
 * @brief Returns the current capacity of the array
 * 
 * Capacity is the total space allocated, which may be larger than size.
 * Understanding the difference between size and capacity is crucial:
 * - size: how many elements are stored
 * - capacity: how many elements can be stored before resizing
 * 
 * @param array The array to query
 * @return The current capacity (total allocated space)
 */
int array_dinamico_capacity(ArrayDinamico* array) {
  return array->capacity;
}

