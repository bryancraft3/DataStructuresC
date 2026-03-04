#include <stdio.h>
#include <stdlib.h>
#include "list_visitor.h"
#include "list.h"
#include "sorted_list.h"
#include "stack.h"
#include "deque.h"
#include "set.h"

int main(void)
{
	printf("list_t:\n");
	list_t *list = list_create();
	list_append(list, 12);
	list_append(list, 33);
	list_append(list, 77);
	list_append(list, 9);
	list_append(list, 2);
	list_append(list, 120);
	list_t_visitor(list, printer);
	list_delete(&list);

	printf("\nsorted_list_t:\n");
	sorted_list_t *slist = sorted_list_create();
	sorted_list_insert(&slist, 22);
	sorted_list_insert(&slist, 21);
	sorted_list_insert(&slist, 88);
	sorted_list_insert(&slist, 45);
	sorted_list_t_visitor(slist, printer);
	sorted_list_delete(&slist);

	printf("\nstack_t:\n");
	stack_tt *stack = list_create();
	stack_push(stack, 12);
	stack_push(stack, 908);
	stack_push(stack, 33);
	stack_push(stack, -12);
	stack_t_visitor(stack, printer);
	stack_delete(&stack);

	printf("\ndeque_t:\n");
	deque_t *deque = list_create();
	deque_enqueue_back(deque, 33);
	deque_enqueue_back(deque, -22);
	deque_enqueue_back(deque, 8);
	deque_t_visitor(deque, printer);
	deque_delete(&deque);

	printf("\nset_t:\n");
	set_t *set = list_create();
	set_insert(set, 33);
	set_insert(set, 312);
	set_insert(set, 12);
	set_insert(set, 34);
	set_t_visitor(set, printer);
	set_delete(&set);

  return 0;
}
