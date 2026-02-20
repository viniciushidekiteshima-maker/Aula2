#include <stdio.h>
#include <stdlib.h>

#include "array_dinamico.h"

/**
 * @brief Initial capacity for the dynamic array
 * 
 * For string building, 10 characters might be small, but it will
 * grow automatically. Could be tuned based on expected string lengths.
 */
#define INITIAL_CAPACITY 10

/**
 * @brief Internal structure for dynamic array
 * 
 * Same implementation as the general dynamic array, but Element
 * is typedef'd to char for this usage.
 */
struct ArrayDinamico {
  Element *array;
  int size;
  int capacity;
};

/**
 * @brief Resizes the array to a new capacity (private function)
 * @param array The array to resize
 * @param new_capacity The new capacity
 */
void array_dinamico_resize(ArrayDinamico* array, int new_capacity);

ArrayDinamico* array_dinamico_create(void) {
  ArrayDinamico* array = malloc(sizeof(ArrayDinamico));
  array->array = malloc(sizeof(Element) * INITIAL_CAPACITY);
  array->size = 0;
  array->capacity = INITIAL_CAPACITY;
  return array;
}

void array_dinamico_destroy(ArrayDinamico* array) {
  free(array->array);
  free(array);
}

void array_dinamico_print(ArrayDinamico* array) {
  for (int i = 0; i < array->size; i++) {
    print_element(array->array[i]);
    printf(" ");
  }
  printf("\n");
}

void array_dinamico_add(ArrayDinamico* array, Element value) {
  if (array->size == array->capacity) {
    array_dinamico_resize(array, array->capacity * 2);
  }
  array->array[array->size] = value;
  array->size++;
}

void array_dinamico_resize(ArrayDinamico* array, int new_capacity) {
  Element *new_array = realloc(array->array, sizeof(Element) * new_capacity);

  if (new_array != NULL) {
    array->array = new_array;
    array->capacity = new_capacity;
  }
}

int array_dinamico_size(ArrayDinamico* array) {
  return array->size;
}

Element array_dinamico_get(ArrayDinamico* array, int index) {
  return array->array[index];
}

