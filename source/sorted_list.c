#include "sorted_list.h"

sorted_list_t * sorted_list_create(void)
{
  return list_create();
}

void sorted_list_delete(sorted_list_t ** list)
{
  list_delete(list);
}

void insertAscending(sorted_list_t** headRef, int data) {
	sorted_list_t* newNode = malloc(sizeof(sorted_list_t));
	newNode->data = malloc(sizeof(int));
	*newNode->data = data;
	sorted_list_t* current = *headRef;

	if (current == NULL || *current->data >= data) {
		newNode->next = current;
		if (current != NULL)
			current->prev = newNode;
		*headRef = newNode;
		return;
	}

	while (current->next != NULL && *current->next->data < data) {
		current = current->next;
	}

	newNode->next = current->next;
	newNode->prev = current;
	if (current->next != NULL)
		current->next->prev = newNode;
	current->next = newNode;
}

int sorted_list_insert(sorted_list_t ** head, int value)
{
	if (*head == NULL)
	{
		errno = 1;

		return 0;
	}

	if ((*head)->data == NULL)
	{
		(*head)->data = malloc(sizeof(int));
		*(*head)->data = value;

		return 1;
	}

	insertAscending(head, value);

	return 1;
}

int sorted_list_remove(sorted_list_t * list, int position)
{
  return list_remove(list, position);
}

int sorted_list_clear(sorted_list_t * list)
{
  return list_clear(list);
}

int sorted_list_contains(sorted_list_t * list, int value)
{
  return list_contains(list, value);
}

int sorted_list_get(sorted_list_t * list, int position, int * value)
{
  return list_get(list, position, value);
}

size_t sorted_list_count(sorted_list_t * list, int value)
{
  return list_count(list, value);
}

size_t sorted_list_size(sorted_list_t * list)
{
  return list_size(list);
}

int sorted_list_print(sorted_list_t * list, FILE * stream)
{
  return list_print(list, stream);
}

int sorted_list_t_visitor(sorted_list_t * sorted_list, visitor_fun visitor)
{
	return list_t_visitor(sorted_list, visitor);
}
