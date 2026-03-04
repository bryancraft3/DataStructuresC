#include "set.h"

set_t * set_create(void)
{
	return list_create();
}

void set_delete(set_t ** set)
{
	if (set == NULL)
	{
		return;
	}

	list_delete(set);
}

int set_insert(set_t * set, int value)
{
	if (set == NULL)
	{
		errno = 1;

		return 0;
	}

	if (set->data == NULL)
	{
		set->data = malloc(sizeof(int));
		*set->data = value;

		return 1;
	}

	while(set->next != NULL)
	{
		if (value == *set->data)
		{
			errno = 6;

			return 0;
		}

		set = set->next;
	}

	set->next = malloc(sizeof(set_t));
	set = set->next;
	set->data = malloc(sizeof(int));
	*set->data = value;
	set->next = NULL;

	return 1;
}

int set_remove(set_t * set, int value)
{
	if (set == NULL)
	{
		errno = 1;

		return 0;
	}
	else if (set->data == NULL)
	{
		errno = 2;

		return 0;
	}
	else if (set->next == NULL)
  {
    list_t *current = set;
    free(current->data);
    set->data = NULL;

    return 1;
  }

	int count = 0;

	while(set != NULL)
	{
		if (value == *set->data)
		{
			list_remove(set, count);
			errno = 0;

			return 1;
		}

		count++;
		set = set->next;
	}

	errno = 4;

	return 0;
}

int set_clear(set_t * set)
{
	return list_clear(set);
}

int set_contains(set_t * set, int value)
{
	return list_contains(set, value);
}

size_t set_count(set_t * set, int value)
{
	return list_count(set, value);
}

size_t set_size(set_t * set)
{
	return list_size(set);
}

int set_print(set_t * set, FILE * stream)
{
	return list_print(set, stream);
}

int set_t_visitor(set_t * set, visitor_fun visitor)
{
	return list_t_visitor(set, visitor);
}
