#ifndef ELEMENT_H
#define ELEMENT_H

#include <stdio.h>

/**
 * @brief Type definition for matrix elements
 * 
 * Just like with arrays, using typedef allows easy change of data type.
 * A matrix of integers, floats, or any other type is possible by
 * changing just this one line.
 * 
 * This demonstrates separation of concerns: the matrix structure and
 * algorithms are independent of the element type.
 */
typedef int Element;

/**
 * @brief Prints a single element
 * @param e The element to print
 */
void print_element(Element);

#endif
