#ifndef ELEMENT_H
#define ELEMENT_H

/**
 * @brief Element type specialized for character storage
 * 
 * Here we configure the dynamic array to store char instead of int.
 * Same data structure, different data type - this is the power of
 * abstraction and generic code design.
 * 
 * In a language with generics (C++, Java), you'd write Array<char>.
 * In C, we use typedef to create specialized versions.
 */
typedef char Element;

/**
 * @brief Prints a single character element
 * @param element The character to print
 */
void print_element(Element element);

#endif
