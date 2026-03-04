#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

/// Error codes:
/// 0 - no errors
/// 1 - list was never declared
/// 2 - empty list
/// 3 - invalid list index
/// 4 - list does not contain given value
/// 5 - handed over variable of type 'FILE' is NULL

/// @brief double linked list is used to quickly move forward and backward in a list
/// @typedef aliases for the struct '_list_t' are used in order to maintain a modular code, in other words, aliases are used for all the other header files that uses this headers content functionality
typedef struct _list_t
{
  struct _list_t *prev;
  int *data;
  struct _list_t *next;
} list_t, sorted_list_t, stack_tt, deque_t, set_t;

/// @brief allocates memory and sets all the attributes to NULL
/// @return 1 list created successfully; 0 failure: check error code
list_t * list_create(void);

/// @brief deletes all list elements and deallocates memory of the list
/// @param list referenced by a double pointer to deallocate memory for the whole list
void list_delete(list_t ** list);

/// @brief inserts an element with the specified value at the end of the list
/// @param list referenced by a single pointer
/// @param value given value on function-call
///@return 1 value successfully inserted; 0 failure: check error code
int list_append(list_t * list, int value);

/// @brief inserts an element with the specified value at the begin of the list
/// @param list referenced by a single pointer
/// @param value given value on function-call
/// @return 1 value successfully inserted; 0 failure: check error code
int list_prepend(list_t * list, int value);

/// @brief inserts an element with a specified value at a given position into the list
/// @param list referenced by a single pointer
/// @param value given value on function-call
/// @param position given position for inserting into the list
/// @return 1 value successfully inserted at given position; 0 failure: check error code
int list_insert(list_t * list, int value, int position);

/// @brief deletes an element of the list at a given position
/// @param list referenced by a single pointer
/// @param position given position for remove an element
/// @return 1 element successfully removed at given position; 0 failure: check error code
int list_remove(list_t * list, int position);

/// @brief clears the whole list without deleting it
/// @param list referenced by a single pointer
/// @return 1 list cleared successful; 0 failure: check error code
int list_clear(list_t * list);

/// @brief checks if given value is present
/// @param list referenced by a single pointer
/// @param value given value to look for
/// @return 1 given value exists in list; 0 value could not be found(check error code)
int list_contains(list_t * list, int value);

/// @brief save the value of an element of a given position in a specified variable
/// @param list referenced by a single pointer
/// @param position given position to get value
/// @param value referenced by a single pointer to hand over the value of an element
/// @return 1 value at given position successfully saved; 0 failure: check error code
int list_get(list_t * list, int position, int * value);

/// @brief counts all the elements with the specified value of the give list
/// @param list referenced by a single pointer
/// @param value given value to determine the value to look for
/// @return 1...n outputs the count of a value; 0 failure: check error codes
size_t list_count(list_t * list, int value);

/// @brief counts all the elements of a given list
/// @param list referenced by a single pointer
/// @return 1...n outputs the count of elements in a given list; 0 failure: check error codes
size_t list_size(list_t * list);

/// @brief prints out the content of a given list to a text file
/// @param list referenced by a single pointer
/// @param stream output-stream to write the content of the list
/// @return 1 successfully written to the file; 0 failure: check error codes
int list_print(list_t * list, FILE * stream);

/// @brief created a typedef to give the parameter needed for the visitor
/// @param index number that indicated the position at which the element is currently(starts with 0)
/// @param value value at the current index
typedef void(*visitor_fun)(int index, int value);

/// @brief visitor that performs an operation on a given list
/// @param container given list for an operation
/// @param visitor specifies visitor to be used
/// @return 1 operation successfully performed by visitor; 0 failure: check error code
int list_t_visitor(list_t * container, visitor_fun visitor);

#endif
