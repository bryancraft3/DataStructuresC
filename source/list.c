#include "list.h"

list_t * list_create(void)
{
  list_t *head = malloc(sizeof(list_t));
  head->prev = NULL;
  head->data = NULL;
  head->next = NULL;

  return head;
}

void list_delete(list_t ** list)
{
  if (*list == NULL)
  {
    errno = 1;

    return;
  }
  else if ((*list)->data == NULL)
  {
    free((*list)->data);
    free(*list);
    *list = NULL;

    return;
  }

  while((*list)->next != NULL)
  {
    list_t *prev = *list;
    *list = (*list)->next;
    free(prev->data);
    free(prev);
  }

  free((*list)->data);
  free(*list);

  *list = NULL;
}

int list_append(list_t * list, int value)
{
  if (list == NULL)
  {
    errno = 1;

    return 0;
  }

  if (list->data == NULL)
  {
    list->data = malloc(sizeof(int));
    *list->data = value;
    list->next = NULL;
  }
  else
  {
    while(list->next != NULL)
    {
      list = list->next;
    }

    list_t *new_node = malloc(sizeof(list_t));
    list->next = new_node;
    new_node->prev = list;
    new_node->data = malloc(sizeof(int));
    *new_node->data = value;
    new_node->next = NULL;
  }

  return 1;
}

int list_prepend(list_t * list, int value)
{
  if (list == NULL)
  {
    errno = 1;

    return 0;
  }

  if (list->data == NULL)
  {
    list->data = malloc(sizeof(int));
    *list->data = value;

    return 1;
  }

  int retval = *list->data;
  *list->data = value;
  list_t *new_node = malloc(sizeof(list_t));
  list_t *next = list->next;
  list->next = new_node;
  new_node->prev = list;
  new_node->data = malloc(sizeof(int));
  *new_node->data = retval;
  new_node->next = next;

  return 1;
}

int list_insert(list_t * list, int value, int position)
{
  int size = list_size(list);

  if (list == NULL)
  {
    errno = 1;

    return 0;
  }
  else if (position == 0)
  {
    errno = 0;

    return list_prepend(list, value);
  }

  if (position > size - 1 || position < 0)
  {
    errno = 3;

    return 0;
  }

  for(int i = 0; i < position; i++)
  {
    list = list->next;
  }

  int retval = *list->data;
  list_t *new_node = malloc(sizeof(list_t));
  *list->data = value;
  list_t *next = list->next;
  list->next = new_node;
  new_node->prev = list;
  new_node->data = malloc(sizeof(int));
  *new_node->data = retval;
  new_node->next = next;

  return 1;
}

int list_remove(list_t * list, int position)
{
  int size = list_size(list);

  if (list == NULL)
  {
    errno = 1;

    return 0;
  }
  else if (list->data == NULL)
  {
    errno = 2;

    return 0;
  }
  else if (list->next == NULL && position == 0)
  {
    list_t *current = list;
    free(current->data);
    list->data = NULL;

    return 1;
  }

  if (position > size - 1 || position < 0)
  {
    errno = 3;

    return 0;
  }

  if (position == 0)
  {
    if (list->next == NULL)
    {
      list->data = NULL;
    }
    else
    {
      list_t *delete_node = list->next;

      *list->data = *list->next->data;
      list->next = list->next->next;

      free(delete_node->data);
      free(delete_node);
    }
  }
  else if (position > size - 2)
  {
    for(int i = 0; i < position - 1; i++)
    {
      list = list->next;
    }

    list_t *delete_node = list->next;
    list->next = NULL;

    free(delete_node->data);
    free(delete_node);
  }
  else
  {
    for(int i = 0; i < position; i++)
    {
      list = list->next;
    }

    list_t *delete_node = list->next;

    *list->data = *list->next->data;
    list->next = list->next->next;

    free(delete_node->data);
    free(delete_node);
  }

  return 1;
}

void list_pop(list_t * list)
{
  if (list->next == NULL)
  {
    list->data = NULL;

    return;
  }

  while(list->next->next != NULL)
  {
    list = list->next;
  }

  free(list->next->data);
  free(list->next);
  list->next = NULL;
}

int list_clear(list_t * list)
{
  if (list == NULL)
  {
    errno = 1;

    return 0;
  }

  while(list->next != NULL)
  {
    list_pop(list);
  }

  free(list->data);
  list->data = NULL;

  return 1;
}

int list_contains(list_t * list, int value)
{
  if (list == NULL)
  {
    errno = 1;

    return 0;
  }
  else if (list->data == NULL)
  {
    errno = 2;

    return 0;
  }

  while(list != NULL)
  {
    if (*list->data == value)
    {
      return 1;
    }

    list = list->next;
  }

  errno = 4;

  return 0;
}

int list_get(list_t * list, int position, int * value)
{
  int size = list_size(list);

  if (list == NULL)
  {
    *value = 0;
    errno = 1;

    return 0;
  }
  else if (list->data == NULL)
  {
    *value = 0;
    errno = 2;

    return 0;
  }

  if (position > size - 1 || position < 0)
  {
    *value = 0;
    errno = 3;

    return 0;
  }

  for(int i = 0; i < position; i++)
  {
    list = list->next;
  }

  *value = *list->data;

  return 1;
}

size_t list_count(list_t * list, int value)
{
  if (list == NULL)
  {
    errno = 1;

    return 0;
  }
  else if (list->data == NULL)
  {
    errno = 2;

    return 0;
  }

  int count = 0;

  while(list != NULL && list->data != NULL)
  {
    if (*list->data == value)
    {
      count++;
    }

    list = list->next;
  }

  if (count == 0)
  {
    errno = 4;
  }

  return count;
}

size_t list_size(list_t * list)
{
  if (list == NULL)
  {
    errno = 1;

    return 0;
  }
  else if (list->data == NULL)
  {
    errno = 2;

    return 0;
  }

  size_t size = 1;

  while(list->next != NULL)
  {
    size++;
    list = list->next;
  }

  return size;
}

int list_print(list_t * list, FILE * stream)
{
  if (list == NULL)
  {
    errno = 1;

    return 0;
  }
  else if (list->data == NULL)
  {
    errno = 2;

    return 0;
  }

  if (stream == NULL)
  {
    errno = 5;

    return 0;
  }

  while(list->next != NULL)
  {
    if (list->data == NULL)
    {
      return 1;
    }

    fprintf(stream, "%d ", *list->data);
    list = list->next;
  }

  if (list->data != NULL)
  {
    fprintf(stream, "%d", *list->data);
  }

  return 1;
}

int list_t_visitor(list_t * list, visitor_fun visitor)
{
	if (list == NULL)
	{
    errno = 1;

		return 0;
	}
	else if (list->data == NULL)
	{
    errno = 2;

		return 0;
	}

	int count = 0;

	while(list != NULL)
	{
		visitor(count, *list->data);
		list = list->next;
		count++;
	}

	return 1;
}
