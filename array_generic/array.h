#ifndef ARRAY_H
#define ARRAY_H

typedef struct Array Array;

Array* array_create(int size);
void array_destroy(Array* array);
void* array_get(Array* array, int index);
void array_set(Array* array, int index, void* value);
int array_size(Array* array);

#endif
