#ifndef STACK_H
#define STACK_H

#include "list.h"

/// Error codes:
/// 0 - no errors
/// 1 - list was never declared
/// 2 - empty list
/// 3 - invalid list index
/// 4 - list does not contain given value
/// 5 - handed over variable of type 'FILE' is NULL

/// @brief creates a stack with allocating memory and sets all the attributes to NULL
/// @return a stack of type 'stack_tt' will be returned; 0 failure: check error code
stack_tt * stack_create(void);

/// @brief deletes the whole stack and deallocates the associated memory
/// @param stack references a double pointer for the purpose of deleting the stack
void stack_delete(stack_tt ** stack);

/// @brief adds an element at the begin of the stack with a given value
/// @param stack referenced by a single pointer
/// @param value given value that is meant to be added
/// @return 1 successfully pushed a value to the stack; 0 failure: check error code
int stack_push(stack_tt * stack, int value);

/// @brief checks what value is on top of the stack
/// @param stack referenced by a single pointer
/// @param value referenced variable to hand over the value
/// @return 1 successfully got a value back; 0 failure: check error code
int stack_peek(stack_tt * stack, int * value);

/// @brief removes the first element of the given stack
/// @param stack referenced by a single pointer
/// @param value referenced variable to hand over the value
/// @return 1 successfully removed the first element; 0 failure: check error code
int stack_pop(stack_tt * stack, int * value);

/// @brief clears the whole stack
/// @param stack referenced by a single pointer
/// @return 1 successfully cleared the stack; 0 failure: check error code
int stack_clear(stack_tt * stack);

/// @brief gives back the amount of elements of the given stack
/// @param stack referenced by a single pointer
/// @return 1...n successfully determined the size; 0 failure: check error code
size_t stack_size(stack_tt * stack);

/// @brief prints the whole stack into a text file
/// @param stack referenced by a single pointer
/// @param stream hands over a FILE pointer variable
/// @return 1 successfully written to the given text file; 0 failure: check error code
int stack_print(list_t * stack, FILE * stream);

/// @brief visitor that performs an operation on a given stack
/// @param container stack that is referenced by a single pointer
/// @param visitor specified visitor to do an operation on the given stack
/// @return 1 successfully done an operation; 0 failure: check error code
int stack_t_visitor(stack_tt * container, visitor_fun visitor);

#endif
