#include <stdio.h>
#include "matriz.h"

/**
 * @brief Demonstrates matrix creation and initialization with sequential values
 * 
 * Creates a 3x3 matrix and fills it with values 1-9:
 * [1 2 3]
 * [4 5 6]
 * [7 8 9]
 * 
 * Formula: matrix[i][j] = i * cols + j + 1
 * This is a common way to generate sequential numbers in a 2D structure.
 */
int main(void) {
  Matriz* matriz = matriz_create(3, 3);
  for (size_t i = 0; i < matriz_rows(matriz); i++) {
    for (size_t j = 0; j < matriz_cols(matriz); j++) {
      matriz_set(matriz, i, j, i * matriz_cols(matriz) + j + 1);
    }
  }
  matriz_print(matriz);
  matriz_destroy(matriz);
  return 0;
}
