#include "string_buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Demonstrates efficient string concatenation in a loop
 * 
 * THE PROBLEM: Concatenating n strings in a loop using traditional methods
 * 
 * Traditional approach (inefficient - O(n²)):
 *   char* result = malloc(1); 
 *   result[0] = '\0';
 *   for (each string in array) {
 *       result = realloc(result, strlen(result) + strlen(string) + 1);
 *       strcat(result, string);    // Copies entire result AGAIN each iteration
 *   }
 * 
 * Why is this slow?
 * - First iteration: copy 0 chars + append string[0]
 * - Second iteration: copy all of string[0] + append string[1]
 * - Third iteration: copy all of string[0] and string[1] + append string[2]
 * - ...and so on
 * Total operations: 0 + 1 + 2 + 3 + ... + n = O(n²)
 * 
 * StringBuffer approach (efficient - O(n)):
 *   StringBuffer* sb = string_buffer_create();
 *   for (each string in array) {
 *       string_buffer_append(sb, string);  // Just append to end, no copying
 *   }
 *   char* result = string_buffer_to_string(sb);  // Final copy only
 * 
 * Each character is copied exactly ONCE (when converting to final string).
 */
int main(void) {
    // Array of strings to concatenate
    const char* words[] = {
        "The ", 
        "quick ", 
        "brown ", 
        "fox ", 
        "jumps ", 
        "over ", 
        "the ", 
        "lazy ", 
        "dog."
    };
    int n = 9;

    // EFFICIENT APPROACH: Using StringBuffer
    StringBuffer* sb = string_buffer_create();
    
    for (int i = 0; i < n; i++) {
        string_buffer_append(sb, words[i]);
    }
    
    char* result = string_buffer_to_string(sb);
    printf("Result: %s\n", result);
    
    // Cleanup
    free(result);
    string_buffer_destroy(sb);

    return 0;
}
