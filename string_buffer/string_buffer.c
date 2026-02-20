#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "string_buffer.h"

#include "inc/array_dinamico.h"

/**
 * STRING BUFFER ADT
 * =================
 * 
 * Efficient string concatenation using a dynamic array of characters.
 * 
 * THE PROBLEM: In C, strings are character arrays with static size. Concatenating
 * strings requires creating a new array each time, which is O(n) per operation.
 * Concatenating n strings becomes O(n²) - very slow! Alternatively, you can use a 
 * fixed-size buffer, but that limits the maximum string length.
 * 
 * THE SOLUTION: StringBuffer uses a dynamic array of characters. We append
 * characters one at a time in O(1) amortized time, then convert to a string
 * at the end. This makes n concatenations O(n) instead of O(n²).
 * 
 * This is an example of using one ADT (dynamic array) to build another (string buffer).
 */

/**
 * @brief Internal structure using a dynamic array of characters
 * 
 * This is a great example of CODE REUSE and COMPOSITION:
 * Instead of reimplementing dynamic growth logic, we use the existing
 * ArrayDinamico (configured to store chars). The StringBuffer just
 * provides a string-specific interface on top.
 * 
 * Design pattern: This is called "Adapter" or "Wrapper" - adapting
 * one interface (dynamic array) to another (string buffer).
 */
struct StringBuffer {
  ArrayDinamico* data;  // Holds characters of the string being built
};

/**
 * @brief Creates a new empty string buffer
 * 
 * Initializes an empty buffer ready to receive characters.
 * Uses the dynamic array internally, starting with its default capacity.
 * 
 * @return Pointer to the newly created string buffer
 */
StringBuffer* string_buffer_create(void) {
  // Allocate the StringBuffer wrapper structure
  StringBuffer* sb = malloc(sizeof(StringBuffer));
  
  // Create the underlying dynamic array (starts empty)
  sb->data = array_dinamico_create();

  return sb;
}

/**
 * @brief Destroys the string buffer and frees memory
 * 
 * Frees both the internal dynamic array and the StringBuffer structure.
 * Call this when done building your string to prevent memory leaks.
 * 
 * @param string_buffer The string buffer to destroy
 */
void string_buffer_destroy(StringBuffer* string_buffer) {
  // Destroy the underlying array first
  array_dinamico_destroy(string_buffer->data);
  
  // Then free the wrapper structure
  free(string_buffer);
}

/**
 * @brief Appends a string to the buffer
 * 
 * Adds each character of the string to the buffer one by one.
 * The dynamic array handles growth automatically, so we don't worry
 * about capacity.
 * 
 * This is much more efficient than string concatenation:
 * - Traditional: str = str + "hello" creates a new string each time
 * - StringBuffer: just adds 5 characters to existing array
 * 
 * @param string_buffer The string buffer to modify
 * @param string The null-terminated string to append
 */
void string_buffer_append(StringBuffer* string_buffer, const char* string) {
  // Add each character of the string to the buffer
  // strlen() counts characters until '\0' (null terminator)
  for (int i = 0; i < strlen(string); i++) {
    // array_dinamico_add handles growth automatically
    array_dinamico_add(string_buffer->data, string[i]);
  }
}

/**
 * @brief Converts the buffer to a null-terminated string
 * 
 * Creates a new string with exactly the right size (size + 1 for '\0').
 * Copies all characters from the buffer and adds the null terminator.
 * 
 * IMPORTANT: The caller must free the returned string when done.
 * 
 * After calling this, you can continue appending to the buffer or
 * call it again to get an updated string.
 * 
 * @param string_buffer The string buffer to convert
 * @return A newly allocated null-terminated string (caller must free)
 */
char* string_buffer_to_string(StringBuffer* string_buffer) {
    // Allocate string: size chars + 1 for null terminator '\0'
    char* string = malloc(sizeof(char) * (array_dinamico_size(string_buffer->data) + 1));

    // Copy each character from the buffer to the new string
    for (int i = 0; i < array_dinamico_size(string_buffer->data); i++) {
        string[i] = array_dinamico_get(string_buffer->data, i);
    }
    
    // Add null terminator to make it a valid C string
    // Without this, string functions like printf won't know where the string ends
    string[array_dinamico_size(string_buffer->data)] = '\0';
    
    return string;
}

