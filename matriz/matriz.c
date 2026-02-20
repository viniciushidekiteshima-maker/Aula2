#include <stdio.h>
#include <stdlib.h>
#include "matriz.h"

/**
 * MATRIX ADT (2D Array)
 * =====================
 * 
 * Provides a two-dimensional array abstraction with row-major storage.
 * 
 * Implementation choice: Array of arrays (Element**)
 * - matriz->array[i] is a pointer to row i
 * - matriz->array[i][j] accesses element at row i, column j
 * 
 * Alternative would be a single 1D array with index calculation:
 * position = row * cols + col, but this is less intuitive.
 * 
 * This ADT demonstrates extending 1D array concepts to 2D structures.
 */

/**
 * @brief Internal structure storing a 2D array
 * 
 * Uses double pointer (Element**) for true 2D array:
 * - array: points to array of row pointers
 * - array[i]: points to elements of row i
 * - array[i][j]: the element at row i, column j
 * 
 * Stores dimensions to enable boundary checking and iteration.
 */
struct Matriz {
  Element **array;
  size_t rows;
  size_t cols;
};

/**
 * @brief Creates a new matrix with specified dimensions
 * 
 * Allocates memory in two steps:
 * 1. Array of row pointers (rows many)
 * 2. For each row, an array of elements (cols many)
 * 
 * This creates a proper 2D structure where m[i][j] syntax works naturally.
 * Memory layout: [row0]->[e00,e01,e02,...]
 *                [row1]->[e10,e11,e12,...]
 *                ...
 * 
 * @param rows Number of rows in the matrix
 * @param cols Number of columns in the matrix
 * @return Pointer to the newly created matrix
 */
Matriz* matriz_create(size_t rows, size_t cols) {
  // Allocate the control structure
  Matriz* matriz = malloc(sizeof(Matriz));
  
  // Allocate array of row pointers (this is the "rows" dimension)
  matriz->array = malloc(sizeof(Element *) * rows);
  
  // For each row, allocate an array of elements (the "cols" dimension)
  for (size_t i = 0; i < rows; i++) {
    matriz->array[i] = malloc(sizeof(Element) * cols);
  }
  
  // Store dimensions for later use
  matriz->rows = rows;
  matriz->cols = cols;
  return matriz;
}

/**
 * @brief Destroys the matrix and frees all memory
 * 
 * Must free in correct order for 2D structure:
 * 1. Free each row (there are 'rows' many)
 * 2. Free the array of row pointers
 * 3. Free the matrix structure itself
 * 
 * Forgetting step 1 causes memory leaks (row data remains allocated).
 * 
 * @param matriz The matrix to destroy
 */
void matriz_destroy(Matriz* matriz) {
  // First, free each row (the innermost allocated memory)
  for (size_t i = 0; i < matriz->rows; i++) {
    free(matriz->array[i]);
  }
  // Then free the array of row pointers
  free(matriz->array);
  // Finally free the structure
  free(matriz);
}

/**
 * @brief Prints the matrix in row-major order
 * 
 * Row-major means: print all elements of row 0, then row 1, etc.
 * This is the natural reading order for matrices.
 * 
 * Alternative would be column-major (all of column 0, then column 1, ...)
 * which is less common for display but sometimes used in computation.
 * 
 * @param matriz The matrix to print
 */
void matriz_print(const Matriz* matriz) {
  for (size_t i = 0; i < matriz->rows; i++) {
    for (size_t j = 0; j < matriz->cols; j++) {
      print_element(matriz->array[i][j]);
      printf(" ");
    }
    printf("\n");
  }
}

/**
 * @brief Gets the element at the specified row and column
 * 
 * Uses 0-based indexing: first element is at (0,0).
 * Should validate that row < rows and col < cols in production code.
 * 
 * Accessing matriz->array[row][col] works because of how we allocated:
 * - array[row] gives us the pointer to that row
 * - [col] indexes into that row's array
 * 
 * @param matriz The matrix to access
 * @param row The row index (0 to rows-1)
 * @param col The column index (0 to cols-1)
 * @return The element at position (row, col)
 */
Element matriz_get(const Matriz* matriz, size_t row, size_t col) {
  return matriz->array[row][col];
}

/**
 * @brief Sets the element at the specified row and column
 * 
 * Direct assignment works thanks to our 2D allocation strategy.
 * The [row][col] syntax is natural and matches mathematical notation.
 * 
 * @param matriz The matrix to modify
 * @param row The row index (0 to rows-1)
 * @param col The column index (0 to cols-1)
 * @param value The value to store at position (row, col)
 */
void matriz_set(Matriz* matriz, size_t row, size_t col, Element value) {
  matriz->array[row][col] = value;
}

/**
 * @brief Returns the number of rows in the matrix
 * 
 * @param matriz The matrix to query
 * @return The number of rows
 */
size_t matriz_rows(const Matriz* matriz) {
  return matriz->rows;
}

/**
 * @brief Returns the number of columns in the matrix
 * 
 * @param matriz The matrix to query
 * @return The number of columns
 */
size_t matriz_cols(const Matriz* matriz) {
  return matriz->cols;
}

