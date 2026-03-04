#ifndef SET_H
#define SET_H

#include "list.h"

/// Error codes:
/// 0 - no errors
/// 1 - list was never declared
/// 2 - empty list
/// 3 - invalid list index
/// 4 - list does not contain given value
/// 5 - handed over variable of type 'FILE' is NULL
/// 6 - value already exists in set

/// @brief creates a set and allocates memory to it
/// @return returns a set; 0 failure: check error code
set_t * set_create(void);

/// @brief deletes the whole set and deallocated the associated memory
/// @param set referenced by a double pointer
void set_delete(set_t ** set);

/// @brief inserts a value to the given set
/// @param set referenced by a single pointer
/// @param value given value that will be inserted
/// @return 1 successfully inserted into the set; 0 failure: check error code
int set_insert(set_t * set, int value);

/// @brief removes a specific value from the set
/// @param set referenced by a single pointer
/// @param value given value that will be removed
/// @return 1 successfully removed the given value; 0 failure: check error code
int set_remove(set_t * set, int value);

/// @brief clears the whole list
/// @param set referenced by a single pointer
/// @return 1 successfully cleared the given set; 0 failure: check error code
int set_clear(set_t * set);

/// @brief checks if the given value matches an element in the set
/// @param set referenced by a single pointer
/// @param value given value that will be checked for
/// @return 1 found a match for the given value; 0 failure: check error code
int set_contains(set_t * set, int value);

/// @brief returns the amount of matches with the given value
/// @param set referenced by a single pointer
/// @param value given value for matching the elements in the set
/// @return 1...n atleast one match found in the given set; 0 failure: check error code
size_t set_count(set_t * set, int value);

/// @brief checks for the amount of elements of the given set
/// @param set referenced by a single pointer
/// @return 1...n atleast one element is in the given set; 0 failure: check error code
size_t set_size(set_t * set);

/// @brief prints out the content of the given set into a text file
/// @param set referenced by a single pointer
/// @param stream pointer variable of type 'FILE' that contains the file name
/// @return 1 successfully written to the text file; 0 failure: check error code
int set_print(set_t * set, FILE * stream);

/// @brief visitor that performs an operation on the given set
/// @param container set that is referenced by a single pointer
/// @param visitor specified visitor to do an operation on the given set
/// @return 1 successfully performed an operation; 0 failure: check error code
int set_t_visitor(set_t * container, visitor_fun visitor);

#endif
