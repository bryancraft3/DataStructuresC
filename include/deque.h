#ifndef DEQUE_H
#define DEQUE_H

#include "list.h"

/// Error codes:
/// 0 - no errors
/// 1 - list was never declared
/// 2 - empty list
/// 3 - invalid list index
/// 4 - list does not contain given value
/// 5 - handed over variable of type 'FILE' is NULL

/// @brief creates a deque and allocates memory to it
/// @return returns deque of type 'deque_t'
deque_t * deque_create(void);

/// @brief deletes the whole deque and deallocates the associated memory
/// @param deque referenced by a double pointer
void deque_delete(deque_t ** deque);

/// @brief inserts a value at the front of the deque
/// @param deque referenced by a single pointer
/// @param value given value that will be inserted
/// @return 1 successfully inserted the value; 0 failure: check error code
int deque_enqueue_front(deque_t * deque, int value);

/// @brief returns the value of the front of the deque and also removes it from the deque
/// @param deque referenced by a single pointer
/// @param value referenced variable that saves the value of the front of the deque
/// @return 1 successfully removed the first element; 0 failure: check error code
int deque_dequeue_front(deque_t * deque, int * value);

/// @brief check the value of the first element of the deque
/// @param deque referenced by a pointer
/// @param value referenced variable that saves the value of the front of the deque
/// @return 1 successfully read the value of the first element; 0 failure: check error code
int deque_peek_front(deque_t * deque, int * value);

/// @brief inserts a value at the end of the deque
/// @param deque referenced by a single pointer
/// @param value given value that will be inserted
/// @return 1 successfully inserted into the deque; 0 failure: check error code
int deque_enqueue_back(deque_t * deque, int value);

/// @brief saves the value of the last element of the deque and also remove that element
/// @param deque referenced by a single pointer
/// @param value referenced variable that saves the value of the last element
/// @return 1 successfully removed the last element; 0 failure: check error code
int deque_dequeue_back(deque_t * deque, int * value);

/// @brief checks the value of the last element of the deque
/// @param deque referenced by a single pointer
/// @param value referenced variable that saves the value of the last element
/// @return 1 successfully checked for the last element; 0 failure: check error code
int deque_peek_back(deque_t * deque, int * value);

/// @brief clears the whole deque
/// @param deque referenced by a single pointer
/// @return 1 successfully cleared the deque; 0 failure: check error code
int deque_clear(deque_t * deque);

/// @brief checks for the amount of elements of the given deque
/// @param deque referenced by a single pointer
/// @return 1...n successfully determined the size of the deque; 0 failure: check error code
size_t deque_size(deque_t * deque);

/// @brief prints out the given deque into a text file
/// @param deque referenced by a single pointer
/// @param stream referenced variable of type 'FILE' that contains the file name
/// @return 1 successfully written to the text file; 0 failure: check error code
int deque_print(deque_t * deque, FILE * stream);

/// @brief visitor that performs an operation on the given deque
/// @param container deque that is referenced by a single pointer
/// @param visitor specified visitor that performs an operation
/// @return 1 successfully done an operation; 0 failure: check error code
int deque_t_visitor(deque_t * container, visitor_fun visitor);

#endif
