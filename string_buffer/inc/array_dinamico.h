#ifndef ARRAY_DINAMICO_H
#define ARRAY_DINAMICO_H

#include "element.h"

/**
 * @brief Dynamic array ADT for internal use by StringBuffer
 * 
 * This is the same dynamic array implementation as before, but
 * configured to store chars (see element.h). This demonstrates
 * how a generic implementation can be reused in different contexts.
 * 
 * The StringBuffer doesn't expose this to users - it's an
 * implementation detail (private dependency).
 */

typedef struct ArrayDinamico ArrayDinamico;

ArrayDinamico* array_dinamico_create(void);
void array_dinamico_destroy(ArrayDinamico* array);
void array_dinamico_print(ArrayDinamico* array);
Element array_dinamico_get(ArrayDinamico* array, int index);
void array_dinamico_set(ArrayDinamico* array, int index, Element value);
int array_dinamico_size(ArrayDinamico* array);
int array_dinamico_capacity(ArrayDinamico* array);
void array_dinamico_add(ArrayDinamico* array, Element value);

#endif
