#ifndef SORTED_LIST_H
#define SORTED_LIST_H

#include "list.h"

/// Error codes:
/// 0 - no errors
/// 1 - list was never declared
/// 2 - empty list
/// 3 - invalid list index
/// 4 - list does not contain given value
/// 5 - handed over variable of type 'FILE' is NULL

/// @brief creates a list and allocates memory for it
/// @return a list of type 'sorted_list_t' will be returned; 0 failure: check error code
sorted_list_t * sorted_list_create(void);

/// @brief deletes the given list and deallocated the associated memory
/// @param list referenced by a double pointer
void sorted_list_delete(sorted_list_t ** list);

/// @brief inserts a value at a position in the given list that is sorted ascending
/// @param list referenced by a double pointer for the purpose of moving the list
/// @param value given value that will be inserted
/// @return 1 successfully inserted the given value; 0 failure: check error code
int sorted_list_insert(sorted_list_t ** list, int value);

/// @brief removes an element of the list at a specified position
/// @param list referenced by a single pointer
/// @param position position at which the element will be removed
/// @return 1 successfully removed the element; 0 failure: check error code
int sorted_list_remove(sorted_list_t * list, int position);

/// @brief clears the whole list
/// @param list referenced by a single pointer
/// @return 1 successfully cleared the whole list; 0 failure: check error code
int sorted_list_clear(sorted_list_t * list);

/// @brief check if the given value in the given list exists
/// @param list referenced by a single pointer
/// @param value given value to look for in the list
/// @return 1 given value was found in the given list; 0 failure: check error code
int sorted_list_contains(sorted_list_t * list, int value);

/// @brief hands over a value, that is found on a specified position in the list
/// @param list referenced by a single pointer
/// @param position given position at which the value will be read
/// @param value hands over a value that was found at the given position by reference
/// @return 1 successfully found a value and the specified position; 0 failure: check error code
int sorted_list_get(sorted_list_t * list, int position, int * value);

/// @brief counts the numbers that are in the list that matches the given value
/// @param list referenced by a single pointer
/// @param value given value to look for in the list
/// @return 1...n successfully found atleast one match; 0 failure: check error code
size_t sorted_list_count(sorted_list_t * list, int value);

/// @brief returns the amount of elements of the list
/// @param list referenced by a single pointer
/// @return returns the size of the list
size_t sorted_list_size(sorted_list_t * list);

/// @brief prints out the content of the whole list into a text file
/// @param list referenced by a single pointer
/// @param stream pointer variable of type 'FILE' that contains the file name
/// @return 1 successfully written to the text file; 0 failure: check error codes
int sorted_list_print(sorted_list_t * list, FILE * stream);

/// @brief visitor that performs an operations on the given list
/// @param container list that is referenced by a single pointer
/// @param visitor given visitor to perform a specific operation
/// @return 1 successfully done an operation; 0 failure: check error code
int sorted_list_t_visitor(sorted_list_t * container, visitor_fun visitor);

#endif
