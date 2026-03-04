#include "stack.h"

stack_tt * stack_create(void)
{
	return list_create();
}

void stack_delete(stack_tt ** stack)
{
	list_delete(stack);
}

int stack_push(stack_tt * stack, int value)
{
	if (stack == NULL)
	{
		errno = 1;

		return 0;
	}

	list_prepend(stack, value);

	return 1;
}

int stack_peek(stack_tt * stack, int * value)
{
	if (stack == NULL)
	{
		errno = 1;

		return 0;
	}

	list_get(stack, 0, value);

	return 1;
}

int stack_pop(stack_tt * stack, int * value)
{
	if (stack == NULL)
	{
		errno = 1;
		*value = 0;

		return 0;
	}

	if (stack->data == NULL)
	{
		errno = 2;
		*value = 0;

		return 0;
	}

	list_get(stack, 0, value);
	list_remove(stack, 0);

	return 1;
}

int stack_clear(stack_tt * stack)
{
	if (stack == NULL)
	{
		errno = 1;

		return 0;
	}

	list_clear(stack);

	return 1;
}

size_t stack_size(stack_tt * stack)
{
	return list_size(stack);
}

int stack_print(list_t * stack, FILE * stream)
{
	return list_print(stack, stream);
}

int stack_t_visitor(stack_tt * list_stack, visitor_fun visitor)
{
	return list_t_visitor(list_stack, visitor);
}
