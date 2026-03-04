#include "deque.h"

deque_t * deque_create(void)
{
	return list_create();
}

void deque_delete(deque_t ** deque)
{
	if (deque == NULL)
	{
		return;
	}

	list_delete(deque);
}

int deque_enqueue_front(deque_t * deque, int value)
{
	if (deque == NULL)
	{
		errno = 1;

		return 0;
	}

	return list_prepend(deque, value);
}

int deque_dequeue_front(deque_t * deque, int * value)
{
	if (deque == NULL)
	{
		errno = 1;
		*value = 0;

		return 0;
	}

	if (deque->data == NULL)
	{
		errno = 2;
		*value = 0;

		return 0;
	}

	list_get(deque, 0, value);
	list_remove(deque, 0);

	return 1;
}

int deque_peek_front(deque_t * deque, int * value)
{
	if (deque == NULL)
	{
		errno = 1;

		return 0;
	}

	return list_get(deque, 0, value);
}

int deque_enqueue_back(deque_t * deque, int value)
{
	if (deque == NULL)
	{
		errno = 1;

		return 0;
	}

	return list_append(deque, value);
}

int deque_dequeue_back(deque_t * deque, int * value)
{
	if (deque == NULL)
	{
		errno = 1;
		*value = 0;

		return 0;
	}
	else if (deque->data == NULL)
	{
		errno = 2;
		*value = 0;

		return 0;
	}

	list_get(deque, list_size(deque) - 1, value);

	return list_remove(deque, list_size(deque) - 1);
}

int deque_peek_back(deque_t * deque, int * value)
{
	if (deque == NULL)
	{
		errno = 1;

		return 0;
	}

	return list_get(deque, list_size(deque) - 1, value);
}

int deque_clear(deque_t * deque)
{
	return list_clear(deque);
}

size_t deque_size(deque_t * deque)
{
	return list_size(deque);
}

int deque_print(deque_t * deque, FILE * stream)
{
	return list_print(deque, stream);
}

int deque_t_visitor(deque_t * deque, visitor_fun visitor)
{
	return list_t_visitor(deque, visitor);
}
