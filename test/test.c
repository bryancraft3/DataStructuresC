// the unit test framework
#include "unity.h"

// the header file of the module to be tested
#include "list.h"
#include "sorted_list.h"
#include "stack.h"
#include "deque.h"
#include "set.h"
#include "list_visitor.h"

#include <errno.h>

// setUp is run before each test
// this test does not require any setup
// the framework requires this function to be present
void setUp(void)
{
}

// tearDown is run after each test
// this test does not require any teardown
// the framework requires this function to be present
void tearDown(void)
{
}

/// list test

void list_initialize(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_delete(&list);
}

void list_delete_whole_list(void)
{
  list_t *list = list_create();
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_append_to_list(void)
{
  list_t *list = list_create();
  list_append(list, 55);
  TEST_ASSERT_EQUAL(55, *list->data);
  list_append(list, 44);

  list_t *current = list;
  
  while(current->next != NULL)
  {
    current = current->next;
  }

  TEST_ASSERT_EQUAL(44, *current->data);
  list_delete(&list);
}

void list_prepend_to_list(void)
{
  list_t *list = list_create();
  list_prepend(list, 77);
  TEST_ASSERT_EQUAL(77, *list->data);
  list_prepend(list, 66);
  TEST_ASSERT_EQUAL(66, *list->data);
  list_delete(&list);
}

void list_insert_item(void)
{
  list_t *list = list_create();
  list_append(list, 12);
  list_append(list, 44);
  list_append(list, 57);
  list_insert(list, 3, 1);
  list_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL(3, *current->data);
  list_delete(&list);
}

void list_remove_item(void)
{
  list_t *list = list_create();
  list_append(list, 22);
  list_append(list, 23);
  list_append(list, 24);
  list_append(list, 25);
  list_remove(list, 1);
  list_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL(24, *current->data);
  list_delete(&list);
}

void list_clear_content(void)
{
  list_t *list = list_create();
  list_append(list, 44);
  list_append(list, 33);
  list_append(list, 22);
  list_append(list, 11);
  list_clear(list);
  TEST_ASSERT_NULL(list->data);
  list_delete(&list);
}

void list_contains_item(void)
{
  list_t *list = list_create();
  list_append(list, 44);
  list_append(list, 11);
  list_append(list, 78);
  list_append(list, 56);
  int value = list_contains(list, 11);
  TEST_ASSERT_EQUAL(1, value);
  value = list_contains(list, 100);
  TEST_ASSERT_EQUAL(0, value);
  list_delete(&list);
}

void list_get_item(void)
{
  list_t *list = list_create();
  list_append(list, 33);
  list_append(list, 34);
  list_append(list, 35);
  list_append(list, 36);
  int value;
  list_get(list, 2, &value);
  TEST_ASSERT_EQUAL(35, value);
  list_delete(&list);
}

void list_count_items(void)
{
  list_t *list = list_create();
  list_append(list, 44);
  list_append(list, 42);
  list_append(list, 44);
  list_append(list, 47);
  list_append(list, 44);
  int count = list_count(list, 44);
  TEST_ASSERT_EQUAL(3, count);
  list_delete(&list);
}

void list_size_of_list(void)
{
  list_t *list = list_create();
  list_append(list, 44);
  list_append(list, 42);
  list_append(list, 44);
  list_append(list, 47);
  list_append(list, 44);
  int sizeList = list_size(list);
  TEST_ASSERT_EQUAL(5, sizeList);
  list_delete(&list);
}

void list_print_list(void)
{
  list_t *list = list_create();
  list_append(list, 83);
  list_append(list, 47);
  FILE *stream = fopen("myfile.txt", "w");
  int value = list_print(list, stream);
  TEST_ASSERT_EQUAL(1, value);
  list_delete(&list);
  fclose(stream);
}

void list_visit_items(void)
{
  list_t *list = list_create();
  list_append(list, 45);
  list_append(list, 83);
  int value = list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL(1, value);
  list_delete(&list);
}

/// list test(advanced)

void list_create_advanced(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  TEST_ASSERT_NULL(list->prev);
  TEST_ASSERT_NULL(list->next);
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL(0, size);
  TEST_ASSERT_EQUAL_INT(2, errno);
  list_delete(&list);
}

void list_check_if_delete_can_handle_null(void)
{
  list_t *list = NULL;
  list_delete(&list);
  TEST_ASSERT_EQUAL_INT(1, errno);
}

void list_check_if_delete_can_delete_empty_list(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_delete_list_with_one_entry(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_append(list, 44);
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_delete_list_with_more_than_one_item(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_append(list, 34);
  list_append(list, 35);
  list_append(list, 36);
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL_size_t(3, size);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_append_in_null_list(void)
{
  list_t *list = NULL;
  int value = list_append(list, 78);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  int size = list_size(list);
  TEST_ASSERT_EQUAL_INT(0, size);
  errno = 0;
}

void list_append_in_empty_list(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  int value = list_append(list, 45);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  TEST_ASSERT_EQUAL_INT(45, *list->data);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_append_in_filled_list(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_append(list, 45);
  list_append(list, 43);
  list_append(list, 46);
  TEST_ASSERT_EQUAL_INT(0, errno);
  TEST_ASSERT_EQUAL_INT(45, *list->data);
  int size = list_size(list);
  TEST_ASSERT_EQUAL_INT(3, size);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_prepend_in_null_list(void)
{
  list_t *list = NULL;
  int value = list_prepend(list, 55);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  TEST_ASSERT_NULL(list);
  errno = 0;
}

void list_prepend_in_empty_list(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  int value = list_prepend(list, 34);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  TEST_ASSERT_EQUAL_INT(34, *list->data);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_prepend_in_filled_list(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_prepend(list, 34);
  list_prepend(list, 35);
  list_prepend(list, 36);
  TEST_ASSERT_EQUAL_INT(0, errno);
  TEST_ASSERT_EQUAL_INT(36, *list->data);
  list_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL_INT(35, *current->data);
  current = current->next;
  TEST_ASSERT_EQUAL_INT(34, *current->data);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_insert_in_null_list(void)
{
  list_t *list = NULL;
  int value = list_insert(list, 32, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void list_insert_in_empty_list(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  int value = list_insert(list, 46, 0);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_insert_in_filled_list_at_begin(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_append(list, 12);
  list_append(list, 13);
  list_append(list, 14);
  int value = list_insert(list, 23, 0);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(23, *list->data);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_insert_in_filled_list_at_end(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_insert(list, 23, 0);
  list_insert(list, 24, 0);
  list_insert(list, 25, 0);
  TEST_ASSERT_EQUAL_INT(25, *list->data);
  list_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL_INT(24, *current->data);
  current = current->next;
  TEST_ASSERT_EQUAL_INT(23, *current->data);
  int value = list_insert(list, 88, list_size(list) - 1);
  TEST_ASSERT_EQUAL_INT(1, value);
  list_t *last = list;

  while(last->next->next != NULL)
  {
    last = last->next;
  }

  TEST_ASSERT_EQUAL_INT(88, *last->data);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_insert_in_filled_list_in_the_middle(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_insert(list, 23, 0);
  list_insert(list, 24, 0);
  list_insert(list, 25, 0);
  TEST_ASSERT_EQUAL_INT(25, *list->data);
  list_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL_INT(24, *current->data);
  current = current->next;
  TEST_ASSERT_EQUAL_INT(23, *current->data);
  int value = list_insert(list, 45, 1);
  TEST_ASSERT_EQUAL_INT(1, value);
  list_t *middle = list;

  middle = middle->next;

  TEST_ASSERT_EQUAL_INT(45, *middle->data);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_insert_in_negative_position(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_append(list, 22);
  list_append(list, 25);
  int value = list_insert(list, 55, -1);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(3, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_insert_in_out_of_range_position_in_empty_list(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  int value = list_insert(list, 55, 100);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(3, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_insert_in_out_of_range_position_in_filled_list(void)
{
  list_t *list = list_create();
  TEST_ASSERT_NOT_NULL(list);
  list_append(list, 22);
  list_append(list, 25);
  int value = list_insert(list, 55, 100);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(3, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_remove_in_null_list(void)
{
  list_t *list = NULL;
  int value = list_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void list_remove_in_empty_list(void)
{
  list_t *list = list_create();
  int value = list_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_remove_at_negative_position(void)
{
  list_t *list = list_create();
  list_append(list, 89);
  int value = list_remove(list, -1);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(3, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_remove_at_out_of_range_position_in_empty_list(void)
{
  list_t *list = list_create();
  int value = list_remove(list, 100);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_remove_at_out_of_range_position_in_filled_list(void)
{
  list_t *list = list_create();
  list_append(list, 82);
  list_append(list, 65);
  int value = list_remove(list, 100);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(3, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_remove_in_filled_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 82);
  int value = list_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_remove_first_entry_in_filled_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 82);
  list_append(list, 22);
  list_append(list, 67);
  int value = list_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_remove_last_entry_in_filled_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 82);
  list_append(list, 22);
  list_append(list, 67);
  int value = list_remove(list, list_size(list) - 1);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_remove_middle_entry_in_filled_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 82);
  list_append(list, 22);
  list_append(list, 67);
  int value = list_remove(list, 1);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_clear_null_list(void)
{
  list_t *list = NULL;
  int value = list_clear(list);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void list_clear_empty_list(void)
{
  list_t *list = list_create();
  int value = list_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_clear_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 39);
  int value = list_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_clear_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 39);
  list_append(list, 65);
  list_append(list, 34);
  int value = list_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_contains_in_null_list(void)
{
  list_t *list = NULL;
  int value = list_contains(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void list_contains_in_empty_list(void)
{
  list_t *list = list_create();
  int value = list_contains(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_contains_in_filled_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 59);
  int value = list_contains(list, 59);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_contains_first_entry_in_filled_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 59);
  list_append(list, 53);
  list_append(list, 51);
  int value = list_contains(list, 59);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_contains_last_entry_in_filled_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 59);
  list_append(list, 53);
  list_append(list, 51);
  int value = list_contains(list, 51);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_contains_middle_entry_in_filled_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 59);
  list_append(list, 53);
  list_append(list, 51);
  int value = list_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_contains_cannot_find_item_in_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 59);
  int value = list_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_contains_cannot_find_item_in_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 59);
  list_append(list, 57);
  list_append(list, 56);
  int value = list_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_in_null_list(void)
{
  list_t *list = NULL;
  int value;
  int retValue = list_get(list, 0, &value);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(0, retValue);
  TEST_ASSERT_EQUAL_INT(1, errno);
}

void list_get_in_empty_list(void)
{
  list_t *list = list_create();
  int value;
  int retValue = list_get(list, 0, &value);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(0, retValue);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_read_first_item_in_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 83);
  int value;
  int retValue = list_get(list, 0, &value);
  TEST_ASSERT_EQUAL_INT(83, value);
  TEST_ASSERT_EQUAL_INT(1, retValue);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_read_first_item_in_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 83);
  list_append(list, 37);
  list_append(list, 94);
  int value;
  int retValue = list_get(list, 0, &value);
  TEST_ASSERT_EQUAL_INT(83, value);
  TEST_ASSERT_EQUAL_INT(1, retValue);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_read_last_item_in_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 83);
  list_append(list, 37);
  list_append(list, 94);
  int value;
  int retValue = list_get(list, list_size(list) - 1, &value);
  TEST_ASSERT_EQUAL_INT(94, value);
  TEST_ASSERT_EQUAL_INT(1, retValue);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_read_middle_item_in_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 83);
  list_append(list, 37);
  list_append(list, 94);
  int value;
  int retValue = list_get(list, 1, &value);
  TEST_ASSERT_EQUAL_INT(37, value);
  TEST_ASSERT_EQUAL_INT(1, retValue);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_at_negative_position(void)
{
  list_t *list = list_create();
  list_append(list, 83);
  list_append(list, 37);
  list_append(list, 94);
  int value;
  int retValue = list_get(list, -1, &value);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(0, retValue);
  TEST_ASSERT_EQUAL_INT(3, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_at_out_of_range_position_in_empty_list(void)
{
  list_t *list = list_create();
  int value;
  int retValue = list_get(list, 100, &value);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(0, retValue);
  TEST_ASSERT_EQUAL_INT(2, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_at_out_of_range_position_in_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 34);
  int value;
  int retValue = list_get(list, 100, &value);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(0, retValue);
  TEST_ASSERT_EQUAL_INT(3, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_get_at_out_of_range_position_in_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 34);
  list_append(list, 36);
  list_append(list, 31);
  int value;
  int retValue = list_get(list, 100, &value);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(0, retValue);
  TEST_ASSERT_EQUAL_INT(3, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_count_in_null_list(void)
{
  list_t *list = NULL;
  int value = list_count(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void list_count_in_empty_list(void)
{
  list_t *list = list_create();
  int value = list_count(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_count_in_list_with_one_entry_with_a_match(void)
{
  list_t *list = list_create();
  list_append(list, 84);
  int value = list_count(list, 84);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_count_in_list_with_one_entry_with_no_match(void)
{
  list_t *list = list_create();
  list_append(list, 84);
  int value = list_count(list, 12);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_count_in_list_with_more_than_one_entry_with_one_match(void)
{
  list_t *list = list_create();
  list_append(list, 84);
  list_append(list, 34);
  list_append(list, 91);
  int value = list_count(list, 34);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_count_in_list_with_more_than_one_entry_with_multiple_matches(void)
{
  list_t *list = list_create();
  list_append(list, 84);
  list_append(list, 34);
  list_append(list, 31);
  list_append(list, 34);
  list_append(list, 34);
  list_append(list, 91);
  int value = list_count(list, 34);
  TEST_ASSERT_EQUAL_INT(3, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_count_in_list_with_more_than_one_entry_but_no_match(void)
{
  list_t *list = list_create();
  list_append(list, 84);
  list_append(list, 34);
  list_append(list, 91);
  int value = list_count(list, 238);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_size_in_null_list(void)
{
  list_t *list = NULL;
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(1, errno);
  errno = 0;
}

void list_size_in_empty_list(void)
{
  list_t *list = list_create();
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(2, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_size_in_filled_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 93);
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_size_in_filled_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 93);
  list_append(list, 98);
  list_append(list, 92);
  size_t size = list_size(list);
  TEST_ASSERT_EQUAL_size_t(3, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_print_in_null_list(void)
{
  list_t *list = NULL;
  FILE *stream = fopen("myfile.txt", "w");
  int value = list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
  fclose(stream);
}

void list_print_in_empty_list(void)
{
  list_t *list = list_create();
  FILE *stream = fopen("myfile.txt", "w");
  int value = list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void list_print_in_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 88);
  FILE *stream = fopen("myfile.txt", "w");
  int value = list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void list_print_in_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 88);
  list_append(list, 23);
  list_append(list, 76);
  FILE *stream = fopen("myfile.txt", "w");
  int value = list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void list_print_check_if_stream_is_null(void)
{
  list_t *list = list_create();
  list_append(list, 44);
  FILE *stream = NULL;
  int value = list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(5, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_visit_null_list(void)
{
  list_t *list = NULL;
  int value = list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void list_visit_empty_list(void)
{
  list_t *list = list_create();
  int value = list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_visit_list_with_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 38);
  int value = list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void list_visit_list_with_more_than_one_entry(void)
{
  list_t *list = list_create();
  list_append(list, 38);
  list_append(list, 72);
  list_append(list, 84);
  int value = list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  list_delete(&list);
  TEST_ASSERT_NULL(list);
}

/// sorted list test:

void sorted_list_initialize(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(sorted_list);
  sorted_list_delete(&sorted_list);
}

void sorted_list_delete_whole_sorted_list(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_delete(&sorted_list);
  TEST_ASSERT_NULL(sorted_list);
}

void sorted_list_insert_item(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 12);
  sorted_list_insert(&sorted_list, 44);
  sorted_list_insert(&sorted_list, 57);
  list_t *current = sorted_list;
  current = current->next;
  TEST_ASSERT_EQUAL(44, *current->data);
  sorted_list_delete(&sorted_list);
}

void sorted_list_remove_item(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 22);
  sorted_list_insert(&sorted_list, 23);
  sorted_list_insert(&sorted_list, 24);
  sorted_list_insert(&sorted_list, 25);
  sorted_list_remove(sorted_list, 1);
  list_t *current = sorted_list;
  current = current->next;
  TEST_ASSERT_EQUAL(24, *current->data);
  sorted_list_delete(&sorted_list);
}

void sorted_list_clear_content(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 44);
  sorted_list_insert(&sorted_list, 33);
  sorted_list_insert(&sorted_list, 22);
  sorted_list_insert(&sorted_list, 11);
  sorted_list_clear(sorted_list);
  TEST_ASSERT_NULL(sorted_list->data);
  sorted_list_delete(&sorted_list);
}

void sorted_list_contains_item(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 44);
  sorted_list_insert(&sorted_list, 11);
  sorted_list_insert(&sorted_list, 78);
  sorted_list_insert(&sorted_list, 56);
  int value = sorted_list_contains(sorted_list, 11);
  TEST_ASSERT_EQUAL(1, value);
  value = sorted_list_contains(sorted_list, 100);
  TEST_ASSERT_EQUAL(0, value);
  sorted_list_delete(&sorted_list);
}

void sorted_list_get_item(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 33);
  sorted_list_insert(&sorted_list, 34);
  sorted_list_insert(&sorted_list, 35);
  sorted_list_insert(&sorted_list, 36);
  int value;
  sorted_list_get(sorted_list, 2, &value);
  TEST_ASSERT_EQUAL(35, value);
  sorted_list_delete(&sorted_list);
}

void sorted_list_count_items(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 44);
  sorted_list_insert(&sorted_list, 42);
  sorted_list_insert(&sorted_list, 44);
  sorted_list_insert(&sorted_list, 47);
  sorted_list_insert(&sorted_list, 44);
  int count = sorted_list_count(sorted_list, 44);
  TEST_ASSERT_EQUAL(3, count);
  sorted_list_delete(&sorted_list);
}

void sorted_list_size_of_sorted_list(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 44);
  sorted_list_insert(&sorted_list, 42);
  sorted_list_insert(&sorted_list, 44);
  sorted_list_insert(&sorted_list, 47);
  sorted_list_insert(&sorted_list, 44);
  int sizesorted_list = sorted_list_size(sorted_list);
  TEST_ASSERT_EQUAL(5, sizesorted_list);
  sorted_list_delete(&sorted_list);
}

void sorted_list_print_sorted_list(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 83);
  sorted_list_insert(&sorted_list, 47);
  FILE *stream = fopen("myfile.txt", "w");
  int value = sorted_list_print(sorted_list, stream);
  TEST_ASSERT_EQUAL(1, value);
  sorted_list_delete(&sorted_list);
  fclose(stream);
}

void sorted_list_visit_items(void)
{
  sorted_list_t *sorted_list = sorted_list_create();
  sorted_list_insert(&sorted_list, 45);
  sorted_list_insert(&sorted_list, 83);
  sorted_list_insert(&sorted_list, 2);
  sorted_list_insert(&sorted_list, 3);
  sorted_list_insert(&sorted_list, 830);
  sorted_list_insert(&sorted_list, 34);
  int value = sorted_list_t_visitor(sorted_list, printer);
  TEST_ASSERT_EQUAL(1, value);
  sorted_list_delete(&sorted_list);
}

/// sorted_list test(advanced)

void sorted_list_create_advanced(void)
{
  sorted_list_t *list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(list);
  TEST_ASSERT_NULL(list->prev);
  TEST_ASSERT_NULL(list->next);
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL(0, size);
  TEST_ASSERT_EQUAL_INT(2, errno);
  sorted_list_delete(&list);
}

void sorted_list_check_if_delete_can_handle_null(void)
{
  sorted_list_t *list = NULL;
  sorted_list_delete(&list);
  TEST_ASSERT_EQUAL_INT(1, errno);
}

void sorted_list_check_if_delete_can_delete_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(list);
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_delete_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(list);
  sorted_list_insert(&list, 35);
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_delete_sorted_list_with_more_than_one_item(void)
{
  sorted_list_t *list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(list);
  sorted_list_insert(&list, 34);
  sorted_list_insert(&list, 35);
  sorted_list_insert(&list, 36);
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL_size_t(3, size);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_insert_in_null_list(void)
{
  sorted_list_t *list = NULL;
  int value = sorted_list_insert(&list, 32);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void sorted_list_insert_in_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(list);
  int value = sorted_list_insert(&list, 46);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_insert_in_filled_sorted_list_at_begin(void)
{
  sorted_list_t *list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(list);
  sorted_list_insert(&list, 12);
  sorted_list_insert(&list, 13);
  sorted_list_insert(&list, 14);
  int value = sorted_list_insert(&list, 23);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(23, *list->data);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_insert_in_filled_sorted_list_at_end(void)
{
  sorted_list_t *list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(list);
  sorted_list_insert(&list, 23);
  sorted_list_insert(&list, 24);
  sorted_list_insert(&list, 25);
  TEST_ASSERT_EQUAL_INT(25, *list->data);
  sorted_list_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL_INT(24, *current->data);
  current = current->next;
  TEST_ASSERT_EQUAL_INT(23, *current->data);
  int value = sorted_list_insert(&list, 88);
  TEST_ASSERT_EQUAL_INT(1, value);
  sorted_list_t *last = list;

  while(last->next->next != NULL)
  {
    last = last->next;
  }

  TEST_ASSERT_EQUAL_INT(88, *last->data);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_insert_in_filled_sorted_list_in_the_middle(void)
{
  sorted_list_t *list = sorted_list_create();
  TEST_ASSERT_NOT_NULL(list);
  sorted_list_insert(&list, 23);
  sorted_list_insert(&list, 24);
  sorted_list_insert(&list, 25);
  TEST_ASSERT_EQUAL_INT(23, *list->data);
  sorted_list_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL_INT(24, *current->data);
  current = current->next;
  TEST_ASSERT_EQUAL_INT(25, *current->data);
  int value = sorted_list_insert(&list, 45);
  TEST_ASSERT_EQUAL_INT(1, value);
  sorted_list_t *middle = list;

  middle = middle->next;

  TEST_ASSERT_EQUAL_INT(45, *middle->data);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_remove_in_null_list(void)
{
  sorted_list_t *list = NULL;
  int value = sorted_list_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void sorted_list_remove_in_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  int value = sorted_list_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_remove_in_filled_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 82);
  int value = sorted_list_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_remove_first_entry_in_filled_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 82);
  sorted_list_insert(&list, 22);
  sorted_list_insert(&list, 67);
  int value = sorted_list_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_remove_last_entry_in_filled_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 82);
  sorted_list_insert(&list, 22);
  sorted_list_insert(&list, 67);
  int value = sorted_list_remove(list, sorted_list_size(list) - 1);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_remove_middle_entry_in_filled_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 82);
  sorted_list_insert(&list, 22);
  sorted_list_insert(&list, 67);
  int value = sorted_list_remove(list, 1);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_clear_null_list(void)
{
  sorted_list_t *list = NULL;
  int value = sorted_list_clear(list);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void sorted_list_clear_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  int value = sorted_list_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_clear_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 39);
  int value = sorted_list_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_clear_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 39);
  sorted_list_insert(&list, 65);
  sorted_list_insert(&list, 34);
  int value = sorted_list_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_contains_in_null_list(void)
{
  sorted_list_t *list = NULL;
  int value = sorted_list_contains(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void sorted_list_contains_in_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  int value = sorted_list_contains(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_contains_in_filled_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 59);
  int value = sorted_list_contains(list, 59);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_contains_first_entry_in_filled_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 59);
  sorted_list_insert(&list, 53);
  sorted_list_insert(&list, 51);
  int value = sorted_list_contains(list, 59);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_contains_last_entry_in_filled_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 59);
  sorted_list_insert(&list, 53);
  sorted_list_insert(&list, 51);
  int value = sorted_list_contains(list, 51);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_contains_middle_entry_in_filled_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 59);
  sorted_list_insert(&list, 53);
  sorted_list_insert(&list, 51);
  int value = sorted_list_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_contains_cannot_find_item_in_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 59);
  int value = sorted_list_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_contains_cannot_find_item_in_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 59);
  sorted_list_insert(&list, 57);
  sorted_list_insert(&list, 56);
  int value = sorted_list_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_get_in_null_list(void)
{
  sorted_list_t *list = NULL;
  int value;
  int retValue = sorted_list_get(list, 0, &value);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(0, retValue);
  TEST_ASSERT_EQUAL_INT(1, errno);
}

void sorted_list_get_in_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  int value;
  int retValue = sorted_list_get(list, 0, &value);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(0, retValue);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_get_read_first_item_in_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 83);
  int value;
  int retValue = sorted_list_get(list, 0, &value);
  TEST_ASSERT_EQUAL_INT(83, value);
  TEST_ASSERT_EQUAL_INT(1, retValue);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_get_read_first_item_in_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 83);
  sorted_list_insert(&list, 37);
  sorted_list_insert(&list, 94);
  int value;
  int retValue = sorted_list_get(list, 0, &value);
  TEST_ASSERT_EQUAL_INT(37, value);
  TEST_ASSERT_EQUAL_INT(1, retValue);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_get_read_last_item_in_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 83);
  sorted_list_insert(&list, 37);
  sorted_list_insert(&list, 94);
  int value;
  int retValue = sorted_list_get(list, sorted_list_size(list) - 1, &value);
  TEST_ASSERT_EQUAL_INT(94, value);
  TEST_ASSERT_EQUAL_INT(1, retValue);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_get_read_middle_item_in_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 83);
  sorted_list_insert(&list, 37);
  sorted_list_insert(&list, 94);
  int value;
  int retValue = sorted_list_get(list, 1, &value);
  TEST_ASSERT_EQUAL_INT(83, value);
  TEST_ASSERT_EQUAL_INT(1, retValue);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_count_in_null_list(void)
{
  sorted_list_t *list = NULL;
  int value = sorted_list_count(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void sorted_list_count_in_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  int value = sorted_list_count(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_count_in_sorted_list_with_one_entry_with_a_match(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 84);
  int value = sorted_list_count(list, 84);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_count_in_sorted_list_with_one_entry_with_no_match(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 84);
  int value = sorted_list_count(list, 12);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_count_in_sorted_list_with_more_than_one_entry_with_one_match(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 84);
  sorted_list_insert(&list, 34);
  sorted_list_insert(&list, 91);
  int value = sorted_list_count(list, 34);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_count_in_sorted_list_with_more_than_one_entry_with_multiple_matches(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 84);
  sorted_list_insert(&list, 34);
  sorted_list_insert(&list, 31);
  sorted_list_insert(&list, 34);
  sorted_list_insert(&list, 34);
  sorted_list_insert(&list, 91);
  int value = sorted_list_count(list, 34);
  TEST_ASSERT_EQUAL_INT(3, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_count_in_sorted_list_with_more_than_one_entry_but_no_match(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 84);
  sorted_list_insert(&list, 34);
  sorted_list_insert(&list, 91);
  int value = sorted_list_count(list, 238);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_size_in_null_list(void)
{
  sorted_list_t *list = NULL;
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(1, errno);
  errno = 0;
}

void sorted_list_size_in_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(2, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_size_in_filled_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 93);
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_size_in_filled_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 93);
  sorted_list_insert(&list, 98);
  sorted_list_insert(&list, 92);
  size_t size = sorted_list_size(list);
  TEST_ASSERT_EQUAL_size_t(3, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_print_in_null_list(void)
{
  sorted_list_t *list = NULL;
  FILE *stream = fopen("myfile.txt", "w");
  int value = sorted_list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
  fclose(stream);
}

void sorted_list_print_in_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  FILE *stream = fopen("myfile.txt", "w");
  int value = sorted_list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void sorted_list_print_in_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 88);
  FILE *stream = fopen("myfile.txt", "w");
  int value = sorted_list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void sorted_list_print_in_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 88);
  sorted_list_insert(&list, 23);
  sorted_list_insert(&list, 76);
  FILE *stream = fopen("myfile.txt", "w");
  int value = sorted_list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void sorted_list_print_check_if_stream_is_null(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 44);
  FILE *stream = NULL;
  int value = sorted_list_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(5, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_visit_null_list(void)
{
  sorted_list_t *list = NULL;
  int value = sorted_list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void sorted_list_visit_empty_list(void)
{
  sorted_list_t *list = sorted_list_create();
  int value = sorted_list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_visit_sorted_list_with_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 38);
  int value = sorted_list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

void sorted_list_visit_sorted_list_with_more_than_one_entry(void)
{
  sorted_list_t *list = sorted_list_create();
  sorted_list_insert(&list, 38);
  sorted_list_insert(&list, 72);
  sorted_list_insert(&list, 84);
  int value = sorted_list_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  sorted_list_delete(&list);
  TEST_ASSERT_NULL(list);
}

/// stack test(advanced)

void stack_create_advanced(void)
{
  stack_tt *stack = stack_create();
  TEST_ASSERT_NOT_NULL(stack);
  TEST_ASSERT_NULL(stack->prev);
  TEST_ASSERT_NULL(stack->next);
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL(0, size);
  TEST_ASSERT_EQUAL_INT(2, errno);
  stack_delete(&stack);
}

void stack_check_if_delete_can_handle_null(void)
{
  stack_tt *stack = NULL;
  stack_delete(&stack);
  TEST_ASSERT_EQUAL_INT(1, errno);
}

void stack_check_if_delete_can_delete_empty_stack(void)
{
  stack_tt *stack = stack_create();
  TEST_ASSERT_NOT_NULL(stack);
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL_size_t(0, size);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_delete_stack_with_one_entry(void)
{
  stack_tt *stack = stack_create();
  TEST_ASSERT_NOT_NULL(stack);
  stack_push(stack, 44);
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL_size_t(1, size);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_delete_stack_with_more_than_one_item(void)
{
  stack_tt *stack = stack_create();
  TEST_ASSERT_NOT_NULL(stack);
  stack_push(stack, 34);
  stack_push(stack, 35);
  stack_push(stack, 36);
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL_size_t(3, size);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_push_in_null_stack(void)
{
  stack_tt *stack = NULL;
  int value = stack_push(stack, 32);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void stack_push_in_empty_stack(void)
{
  stack_tt *stack = stack_create();
  TEST_ASSERT_NOT_NULL(stack);
  int value = stack_push(stack, 46);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL_size_t(1, size);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_push_in_filled_stack_at_begin(void)
{
  stack_tt *stack = stack_create();
  TEST_ASSERT_NOT_NULL(stack);
  stack_push(stack, 12);
  stack_push(stack, 13);
  stack_push(stack, 14);
  int value = stack_push(stack, 23);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(23, *stack->data);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_pop_in_null_stack(void)
{
  stack_tt *stack = NULL;
  int value;
  int retVal = stack_pop(stack, &value);
  TEST_ASSERT_EQUAL_INT(0, retVal);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void stack_pop_in_empty_stack(void)
{
  stack_tt *stack = stack_create();
  int value;
  int retVal = stack_pop(stack, &value);
  TEST_ASSERT_EQUAL_INT(0, retVal);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_pop_in_filled_stack_with_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 82);
  int value;
  int retVal = stack_pop(stack, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(82, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_pop_first_entry_in_filled_stack_with_more_than_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 82);
  stack_push(stack, 22);
  stack_push(stack, 67);
  int value;
  int retVal = stack_pop(stack, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(67, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_pop_last_entry_in_filled_stack_with_more_than_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 82);
  stack_push(stack, 22);
  stack_push(stack, 67);
  int value;
  int retVal = stack_pop(stack, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(67, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_pop_middle_entry_in_filled_stack_with_more_than_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 82);
  stack_push(stack, 22);
  stack_push(stack, 67);
  int value;
  int retVal = stack_pop(stack, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(67, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_clear_null_stack(void)
{
  stack_tt *stack = NULL;
  int value = stack_clear(stack);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void stack_clear_empty_stack(void)
{
  stack_tt *stack = stack_create();
  int value = stack_clear(stack);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_clear_stack_with_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 39);
  int value = stack_clear(stack);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_clear_stack_with_more_than_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 39);
  stack_push(stack, 65);
  stack_push(stack, 34);
  int value = stack_clear(stack);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_size_in_null_stack(void)
{
  stack_tt *stack = NULL;
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(1, errno);
  errno = 0;
}

void stack_size_in_empty_stack(void)
{
  stack_tt *stack = stack_create();
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(2, errno);
  errno = 0;
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_size_in_filled_stack_with_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 93);
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL_size_t(1, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_size_in_filled_stack_with_more_than_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 93);
  stack_push(stack, 98);
  stack_push(stack, 92);
  size_t size = stack_size(stack);
  TEST_ASSERT_EQUAL_size_t(3, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_print_in_null_stack(void)
{
  stack_tt *stack = NULL;
  FILE *stream = fopen("myfile.txt", "w");
  int value = stack_print(stack, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
  fclose(stream);
}

void stack_print_in_empty_stack(void)
{
  stack_tt *stack = stack_create();
  FILE *stream = fopen("myfile.txt", "w");
  int value = stack_print(stack, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
  fclose(stream);
}

void stack_print_in_stack_with_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 88);
  FILE *stream = fopen("myfile.txt", "w");
  int value = stack_print(stack, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
  fclose(stream);
}

void stack_print_in_stack_with_more_than_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 88);
  stack_push(stack, 23);
  stack_push(stack, 76);
  FILE *stream = fopen("myfile.txt", "w");
  int value = stack_print(stack, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
  fclose(stream);
}

void stack_print_check_if_stream_is_null(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 44);
  FILE *stream = NULL;
  int value = stack_print(stack, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(5, errno);
  errno = 0;
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_visit_null_stack(void)
{
  stack_tt *stack = NULL;
  int value = stack_t_visitor(stack, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void stack_visit_empty_stack(void)
{
  stack_tt *stack = stack_create();
  int value = stack_t_visitor(stack, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_visit_stack_with_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 38);
  int value = stack_t_visitor(stack, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_visit_stack_with_more_than_one_entry(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 38);
  stack_push(stack, 72);
  stack_push(stack, 84);
  int value = stack_t_visitor(stack, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

/// deque test(advanced)

void deque_create_advanced(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  TEST_ASSERT_NULL(deque->prev);
  TEST_ASSERT_NULL(deque->next);
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL(0, size);
  TEST_ASSERT_EQUAL_INT(2, errno);
  deque_delete(&deque);
}

void deque_check_if_delete_can_handle_null(void)
{
  deque_t *deque = NULL;
  deque_delete(&deque);
  TEST_ASSERT_EQUAL_INT(1, errno);
}

void deque_check_if_delete_can_delete_empty_deque(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(0, size);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_delete_deque_with_one_entry(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  deque_enqueue_front(deque, 44);
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(1, size);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_delete_deque_with_more_than_one_item(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  deque_enqueue_front(deque, 34);
  deque_enqueue_front(deque, 35);
  deque_enqueue_front(deque, 36);
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(3, size);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_enqueue_front_in_null_deque(void)
{
  deque_t *deque = NULL;
  int value = deque_enqueue_front(deque, 32);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void deque_enqueue_front_in_empty_deque(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  int value = deque_enqueue_front(deque, 46);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(1, size);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_enqueue_front_in_filled_deque_with_one_item(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  deque_enqueue_front(deque, 12);
  int value = deque_enqueue_front(deque, 23);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(23, *deque->data);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_enqueue_front_in_filled_deque_with_more_than_one_item(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  deque_enqueue_front(deque, 12);
  deque_enqueue_front(deque, 13);
  deque_enqueue_front(deque, 14);
  int value = deque_enqueue_front(deque, 23);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(23, *deque->data);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_dequeue_front_in_null_deque(void)
{
  deque_t *deque = NULL;
  int value;
  int retVal = deque_dequeue_front(deque, &value);
  TEST_ASSERT_EQUAL_INT(0, retVal);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void deque_dequeue_front_in_empty_deque(void)
{
  deque_t *deque = deque_create();
  int value;
  int retVal = deque_dequeue_front(deque, &value);
  TEST_ASSERT_EQUAL_INT(0, retVal);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_dequeue_front_in_filled_deque_with_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 82);
  int value;
  int retVal = deque_dequeue_front(deque, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(82, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_dequeue_front_in_filled_deque_with_more_than_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 82);
  deque_enqueue_front(deque, 22);
  deque_enqueue_front(deque, 67);
  int value;
  int retVal = deque_dequeue_front(deque, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(67, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_peek_at_the_front_advanced(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 82);
  deque_enqueue_front(deque, 22);
  deque_enqueue_front(deque, 67);
  int value;
  int retVal = deque_peek_front(deque, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(67, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_enqueue_back_in_null_deque(void)
{
  deque_t *deque = NULL;
  int value = deque_enqueue_back(deque, 32);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void deque_enqueue_back_in_empty_deque(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  int value = deque_enqueue_back(deque, 46);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(1, size);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_enqueue_back_in_filled_deque_with_one_item(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  deque_enqueue_back(deque, 12);
  int value = deque_enqueue_back(deque, 23);
  TEST_ASSERT_EQUAL_INT(1, value);
  deque_t *current = deque;
  while(current->next != NULL)
  {
    current = current->next;
  }
  TEST_ASSERT_EQUAL_INT(23, *current->data);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_enqueue_back_in_filled_deque_with_more_than_one_item(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  deque_enqueue_back(deque, 12);
  deque_enqueue_back(deque, 13);
  deque_enqueue_back(deque, 14);
  int value = deque_enqueue_back(deque, 23);
  TEST_ASSERT_EQUAL_INT(1, value);
  deque_t *current = deque;
  while(current->next != NULL)
  {
    current = current->next;
  }
  TEST_ASSERT_EQUAL_INT(23, *current->data);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_dequeue_back_in_null_deque(void)
{
  deque_t *deque = NULL;
  int value;
  int retVal = deque_dequeue_back(deque, &value);
  TEST_ASSERT_EQUAL_INT(0, retVal);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void deque_dequeue_back_in_empty_deque(void)
{
  deque_t *deque = deque_create();
  int value;
  int retVal = deque_dequeue_back(deque, &value);
  TEST_ASSERT_EQUAL_INT(0, retVal);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_dequeue_back_in_filled_deque_with_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 82);
  int value;
  int retVal = deque_dequeue_back(deque, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(82, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_dequeue_back_in_filled_deque_with_more_than_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 82);
  deque_enqueue_back(deque, 22);
  deque_enqueue_back(deque, 67);
  int value;
  int retVal = deque_dequeue_back(deque, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(67, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_peek_at_the_back_advanced(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 82);
  deque_enqueue_front(deque, 22);
  deque_enqueue_front(deque, 67);
  int value;
  int retVal = deque_peek_back(deque, &value);
  TEST_ASSERT_EQUAL_INT(1, retVal);
  TEST_ASSERT_EQUAL_INT(82, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_clear_null_deque(void)
{
  deque_t *deque = NULL;
  int value = deque_clear(deque);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void deque_clear_empty_deque(void)
{
  deque_t *deque = deque_create();
  int value = deque_clear(deque);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_clear_deque_with_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 39);
  int value = deque_clear(deque);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_clear_deque_with_more_than_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 39);
  deque_enqueue_front(deque, 65);
  deque_enqueue_front(deque, 34);
  int value = deque_clear(deque);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_size_in_null_deque(void)
{
  deque_t *deque = NULL;
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(1, errno);
  errno = 0;
}

void deque_size_in_empty_deque(void)
{
  deque_t *deque = deque_create();
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(2, errno);
  errno = 0;
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_size_in_filled_deque_with_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 93);
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(1, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_size_in_filled_deque_with_more_than_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 93);
  deque_enqueue_front(deque, 98);
  deque_enqueue_front(deque, 92);
  size_t size = deque_size(deque);
  TEST_ASSERT_EQUAL_size_t(3, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_print_in_null_deque(void)
{
  deque_t *deque = NULL;
  FILE *stream = fopen("myfile.txt", "w");
  int value = deque_print(deque, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
  fclose(stream);
}

void deque_print_in_empty_deque(void)
{
  deque_t *deque = deque_create();
  FILE *stream = fopen("myfile.txt", "w");
  int value = deque_print(deque, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
  fclose(stream);
}

void deque_print_in_deque_with_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 88);
  FILE *stream = fopen("myfile.txt", "w");
  int value = deque_print(deque, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
  fclose(stream);
}

void deque_print_in_deque_with_more_than_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 88);
  deque_enqueue_front(deque, 23);
  deque_enqueue_front(deque, 76);
  FILE *stream = fopen("myfile.txt", "w");
  int value = deque_print(deque, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
  fclose(stream);
}

void deque_print_check_if_stream_is_null(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 44);
  FILE *stream = NULL;
  int value = deque_print(deque, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(5, errno);
  errno = 0;
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_visit_null_deque(void)
{
  deque_t *deque = NULL;
  int value = deque_t_visitor(deque, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void deque_visit_empty_deque(void)
{
  deque_t *deque = deque_create();
  int value = deque_t_visitor(deque, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_visit_deque_with_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 38);
  int value = deque_t_visitor(deque, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_visit_deque_with_more_than_one_entry(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 38);
  deque_enqueue_front(deque, 72);
  deque_enqueue_front(deque, 84);
  int value = deque_t_visitor(deque, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

/// set test:

void set_initialize(void)
{
  set_t *set = set_create();
  TEST_ASSERT_NOT_NULL(set);
  set_delete(&set);
}

void set_delete_whole_set(void)
{
  set_t *set = set_create();
  set_delete(&set);
  TEST_ASSERT_NULL(set);
}

void set_insert_item(void)
{
  set_t *set = set_create();
  set_insert(set, 12);
  set_insert(set, 44);
  set_insert(set, 57);
  list_t *current = set;
  current = current->next;
  TEST_ASSERT_EQUAL(44, *current->data);
  set_delete(&set);
}

void set_remove_item(void)
{
  set_t *set = set_create();
  set_insert(set, 22);
  set_insert(set, 23);
  set_insert(set, 24);
  set_insert(set, 25);
  set_remove(set, 22);
  list_t *current = set;
  current = current->next;
  TEST_ASSERT_EQUAL(24, *current->data);
  set_delete(&set);
}

void set_clear_content(void)
{
  set_t *set = set_create();
  set_insert(set, 44);
  set_insert(set, 33);
  set_insert(set, 22);
  set_insert(set, 11);
  set_clear(set);
  TEST_ASSERT_NULL(set->data);
  set_delete(&set);
}

void set_contains_item(void)
{
  set_t *set = set_create();
  set_insert(set, 44);
  set_insert(set, 11);
  set_insert(set, 78);
  set_insert(set, 56);
  int value = set_contains(set, 11);
  TEST_ASSERT_EQUAL(1, value);
  set_delete(&set);
}

void set_print_set(void)
{
  set_t *set = set_create();
  set_insert(set, 83);
  set_insert(set, 47);
  FILE *stream = fopen("myfile.txt", "w");
  int value = set_print(set, stream);
  TEST_ASSERT_EQUAL(1, value);
  set_delete(&set);
  fclose(stream);
}

void set_visit_items(void)
{
  set_t *set = set_create();
  set_insert(set, 45);
  set_insert(set, 83);
  set_insert(set, 2);
  set_insert(set, 3);
  set_insert(set, 830);
  set_insert(set, 34);
  int value = set_t_visitor(set, printer);
  TEST_ASSERT_EQUAL(1, value);
  set_delete(&set);
}

/// set test(advanced)

void set_create_advanced(void)
{
  set_t *list = set_create();
  TEST_ASSERT_NOT_NULL(list);
  TEST_ASSERT_NULL(list->prev);
  TEST_ASSERT_NULL(list->next);
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL(0, size);
  TEST_ASSERT_EQUAL_INT(2, errno);
  set_delete(&list);
}

void set_check_if_delete_can_handle_null(void)
{
  set_t *list = NULL;
  set_delete(&list);
  TEST_ASSERT_EQUAL_INT(1, errno);
}

void set_check_if_delete_can_delete_empty_list(void)
{
  set_t *list = set_create();
  TEST_ASSERT_NOT_NULL(list);
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_delete_set_with_one_entry(void)
{
  set_t *list = set_create();
  TEST_ASSERT_NOT_NULL(list);
  set_insert(list, 35);
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_delete_set_with_more_than_one_item(void)
{
  set_t *list = set_create();
  TEST_ASSERT_NOT_NULL(list);
  set_insert(list, 34);
  set_insert(list, 35);
  set_insert(list, 36);
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL_size_t(3, size);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_insert_in_null_list(void)
{
  set_t *list = NULL;
  int value = set_insert(list, 32);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void set_insert_in_empty_list(void)
{
  set_t *list = set_create();
  TEST_ASSERT_NOT_NULL(list);
  int value = set_insert(list, 46);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_insert_in_filled_set_at_begin(void)
{
  set_t *list = set_create();
  TEST_ASSERT_NOT_NULL(list);
  set_insert(list, 12);
  set_insert(list, 13);
  set_insert(list, 14);
  int value = set_insert(list, 23);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(23, *list->data);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_insert_in_filled_set_at_end(void)
{
  set_t *list = set_create();
  TEST_ASSERT_NOT_NULL(list);
  set_insert(list, 23);
  set_insert(list, 24);
  set_insert(list, 25);
  TEST_ASSERT_EQUAL_INT(25, *list->data);
  set_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL_INT(24, *current->data);
  current = current->next;
  TEST_ASSERT_EQUAL_INT(23, *current->data);
  int value = set_insert(list, 88);
  TEST_ASSERT_EQUAL_INT(1, value);
  set_t *last = list;

  while(last->next->next != NULL)
  {
    last = last->next;
  }

  TEST_ASSERT_EQUAL_INT(88, *last->data);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_insert_in_filled_set_in_the_middle(void)
{
  set_t *list = set_create();
  TEST_ASSERT_NOT_NULL(list);
  set_insert(list, 23);
  set_insert(list, 24);
  set_insert(list, 25);
  TEST_ASSERT_EQUAL_INT(23, *list->data);
  set_t *current = list;
  current = current->next;
  TEST_ASSERT_EQUAL_INT(24, *current->data);
  current = current->next;
  TEST_ASSERT_EQUAL_INT(25, *current->data);
  int value = set_insert(list, 45);
  TEST_ASSERT_EQUAL_INT(1, value);
  set_t *middle = list;

  middle = middle->next;

  TEST_ASSERT_EQUAL_INT(45, *middle->data);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_remove_in_null_list(void)
{
  set_t *list = NULL;
  int value = set_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void set_remove_in_empty_list(void)
{
  set_t *list = set_create();
  int value = set_remove(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_remove_in_filled_set_with_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 82);
  int value = set_remove(list, 82);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_remove_first_entry_in_filled_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 82);
  set_insert(list, 22);
  set_insert(list, 67);
  int value = set_remove(list, 82);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_remove_last_entry_in_filled_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 82);
  set_insert(list, 22);
  set_insert(list, 67);
  int value = set_remove(list, 67);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_remove_middle_entry_in_filled_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 82);
  set_insert(list, 22);
  set_insert(list, 67);
  int value = set_remove(list, 22);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_clear_null_list(void)
{
  set_t *list = NULL;
  int value = set_clear(list);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void set_clear_empty_list(void)
{
  set_t *list = set_create();
  int value = set_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_clear_set_with_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 39);
  int value = set_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_clear_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 39);
  set_insert(list, 65);
  set_insert(list, 34);
  int value = set_clear(list);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_contains_in_null_list(void)
{
  set_t *list = NULL;
  int value = set_contains(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void set_contains_in_empty_list(void)
{
  set_t *list = set_create();
  int value = set_contains(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_contains_in_filled_set_with_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 59);
  int value = set_contains(list, 59);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_contains_first_entry_in_filled_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 59);
  set_insert(list, 53);
  set_insert(list, 51);
  int value = set_contains(list, 59);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_contains_last_entry_in_filled_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 59);
  set_insert(list, 53);
  set_insert(list, 51);
  int value = set_contains(list, 51);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_contains_middle_entry_in_filled_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 59);
  set_insert(list, 53);
  set_insert(list, 51);
  int value = set_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_contains_cannot_find_item_in_set_with_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 59);
  int value = set_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_contains_cannot_find_item_in_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 59);
  set_insert(list, 57);
  set_insert(list, 56);
  int value = set_contains(list, 53);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_count_in_null_list(void)
{
  set_t *list = NULL;
  int value = set_count(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void set_count_in_empty_list(void)
{
  set_t *list = set_create();
  int value = set_count(list, 0);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_count_in_set_with_one_entry_with_a_match(void)
{
  set_t *list = set_create();
  set_insert(list, 84);
  int value = set_count(list, 84);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_count_in_set_with_one_entry_with_no_match(void)
{
  set_t *list = set_create();
  set_insert(list, 84);
  int value = set_count(list, 12);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_count_in_set_with_more_than_one_entry_with_one_match(void)
{
  set_t *list = set_create();
  set_insert(list, 84);
  set_insert(list, 34);
  set_insert(list, 91);
  int value = set_count(list, 34);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_count_in_set_with_more_than_one_entry_with_multiple_matches(void)
{
  set_t *list = set_create();
  set_insert(list, 84);
  set_insert(list, 34);
  set_insert(list, 31);
  set_insert(list, 34);
  set_insert(list, 34);
  set_insert(list, 91);
  int value = set_count(list, 34);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(6, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_count_in_set_with_more_than_one_entry_but_no_match(void)
{
  set_t *list = set_create();
  set_insert(list, 84);
  set_insert(list, 34);
  set_insert(list, 91);
  int value = set_count(list, 238);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(4, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_size_in_null_list(void)
{
  set_t *list = NULL;
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(1, errno);
  errno = 0;
}

void set_size_in_empty_list(void)
{
  set_t *list = set_create();
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL_size_t(0, size);
  TEST_ASSERT_EQUAL_size_t(2, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_size_in_filled_set_with_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 93);
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL_size_t(1, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_size_in_filled_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 93);
  set_insert(list, 98);
  set_insert(list, 92);
  size_t size = set_size(list);
  TEST_ASSERT_EQUAL_size_t(3, size);
  TEST_ASSERT_EQUAL_size_t(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_print_in_null_list(void)
{
  set_t *list = NULL;
  FILE *stream = fopen("myfile.txt", "w");
  int value = set_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
  fclose(stream);
}

void set_print_in_empty_list(void)
{
  set_t *list = set_create();
  FILE *stream = fopen("myfile.txt", "w");
  int value = set_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void set_print_in_set_with_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 88);
  FILE *stream = fopen("myfile.txt", "w");
  int value = set_print(list, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void set_print_in_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 88);
  set_insert(list, 23);
  set_insert(list, 76);
  FILE *stream = fopen("myfile.txt", "w");
  int value = set_print(list, stream);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
  fclose(stream);
}

void set_print_check_if_stream_is_null(void)
{
  set_t *list = set_create();
  set_insert(list, 44);
  FILE *stream = NULL;
  int value = set_print(list, stream);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(5, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_visit_null_list(void)
{
  set_t *list = NULL;
  int value = set_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(1, errno);
  errno = 0;
}

void set_visit_empty_list(void)
{
  set_t *list = set_create();
  int value = set_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(0, value);
  TEST_ASSERT_EQUAL_INT(2, errno);
  errno = 0;
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_visit_set_with_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 38);
  int value = set_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

void set_visit_set_with_more_than_one_entry(void)
{
  set_t *list = set_create();
  set_insert(list, 38);
  set_insert(list, 72);
  set_insert(list, 84);
  int value = set_t_visitor(list, printer);
  TEST_ASSERT_EQUAL_INT(1, value);
  TEST_ASSERT_EQUAL_INT(0, errno);
  set_delete(&list);
  TEST_ASSERT_NULL(list);
}

/// stack test

void stack_create_stack(void)
{
  stack_tt *stack = stack_create();
  TEST_ASSERT_NOT_NULL(stack);
  stack_delete(&stack);
}

void stack_delete_whole_stack(void)
{
  stack_tt *stack = stack_create();
  stack_delete(&stack);
  TEST_ASSERT_NULL(stack);
}

void stack_push_item(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 12);
  TEST_ASSERT_EQUAL(12, *stack->data);
  stack_push(stack, 54);
  TEST_ASSERT_EQUAL(54, *stack->data);
  stack_delete(&stack);
}

void stack_peek_item(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 12);
  stack_push(stack, 54);
  int value;
  stack_peek(stack, &value);
  TEST_ASSERT_EQUAL(54, value);
  stack_delete(&stack);
}

void stack_pop_item(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 12);
  stack_push(stack, 54);
  int value;
  stack_pop(stack, &value);
  TEST_ASSERT_EQUAL(54, value);
  stack_peek(stack, &value);
  TEST_ASSERT_EQUAL(12, value);
  stack_delete(&stack);
}

void stack_clear_stack(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 11);
  stack_push(stack, 34);
  stack_clear(stack);
  TEST_ASSERT_NULL(stack->data);
  stack_delete(&stack);
}

void stack_size_of_stack(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 12);
  stack_push(stack, 54);
  stack_push(stack, 545);
  stack_push(stack, 76);
  int value = stack_size(stack);
  TEST_ASSERT_EQUAL(4, value);
  stack_delete(&stack);
}

void stack_print_whole_stack(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 12);
  stack_push(stack, 54);
  stack_push(stack, 545);
  FILE *stream = fopen("myfile.txt", "w");
  int value = stack_print(stack, stream);
  TEST_ASSERT_EQUAL(1, value);
  stack_delete(&stack);
  fclose(stream);
}

void stack_visit_items(void)
{
  stack_tt *stack = stack_create();
  stack_push(stack, 12);
  stack_push(stack, 54);
  stack_push(stack, 545);
  int value = stack_t_visitor(stack, printer);
  TEST_ASSERT_EQUAL(1, value);
  stack_delete(&stack);
}

/// deque test

void deque_create_deque(void)
{
  deque_t *deque = deque_create();
  TEST_ASSERT_NOT_NULL(deque);
  deque_delete(&deque);
}

void deque_delete_deque(void)
{
  deque_t *deque = deque_create();
  deque_delete(&deque);
  TEST_ASSERT_NULL(deque);
}

void deque_enqueue_at_the_front(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 34);
  TEST_ASSERT_EQUAL(34, *deque->data);
  deque_enqueue_front(deque, 36);
  TEST_ASSERT_EQUAL(36, *deque->data);
  deque_delete(&deque);
}

void deque_dequeue_at_the_front(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 34);
  deque_enqueue_front(deque, 36);
  int value;
  deque_dequeue_front(deque, &value);
  TEST_ASSERT_EQUAL(36, value);
  TEST_ASSERT_EQUAL(34, *deque->data);
  deque_delete(&deque);
}

void deque_peek_at_the_front(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_front(deque, 34);
  deque_enqueue_front(deque, 36);
  deque_enqueue_front(deque, 38);
  int value;
  deque_peek_front(deque, &value);
  TEST_ASSERT_EQUAL(38, value);
  deque_delete(&deque);
}

void deque_enqueue_at_the_back(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 77);
  deque_enqueue_back(deque, 78);
  deque_enqueue_back(deque, 79);
  TEST_ASSERT_EQUAL(77, *deque->data);
  list_t *current = deque;
  current = current->next->next;
  TEST_ASSERT_EQUAL(79, *current->data);
  deque_delete(&deque);
}

void deque_dequeue_at_the_back(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 77);
  deque_enqueue_back(deque, 78);
  deque_enqueue_back(deque, 79);
  int value;
  deque_dequeue_back(deque, &value);
  TEST_ASSERT_EQUAL(79, value);
  deque_delete(&deque);
}

void deque_peek_at_the_back(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 77);
  deque_enqueue_back(deque, 78);
  deque_enqueue_back(deque, 79);
  int value;
  deque_peek_back(deque, &value);
  TEST_ASSERT_EQUAL(79, value);
  deque_delete(&deque);
}

void deque_clear_whole_deque(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 77);
  deque_enqueue_back(deque, 78);
  deque_enqueue_back(deque, 79);
  deque_clear(deque);
  TEST_ASSERT_NULL(deque->data);
  deque_delete(&deque);
}

void deque_size_of_deque(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 77);
  deque_enqueue_back(deque, 78);
  deque_enqueue_back(deque, 79);
  int value = deque_size(deque);
  TEST_ASSERT_EQUAL(3, value);
  deque_delete(&deque);
}

void deque_print_deque(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 77);
  deque_enqueue_back(deque, 78);
  deque_enqueue_back(deque, 79);
  FILE *stream = fopen("myfile.txt", "w");
  int value = deque_print(deque, stream);
  TEST_ASSERT_EQUAL(1, value);
  deque_delete(&deque);
  fclose(stream);
}

void deque_visit_all_items(void)
{
  deque_t *deque = deque_create();
  deque_enqueue_back(deque, 23);
  deque_enqueue_back(deque, 65);
  deque_enqueue_back(deque, 98);
  int value = deque_t_visitor(deque, printer);
  TEST_ASSERT_EQUAL(1, value);
  deque_delete(&deque);
}

int main(void)
{
  UNITY_BEGIN();

  /// list test
  RUN_TEST(list_initialize);
  RUN_TEST(list_delete_whole_list);
  RUN_TEST(list_append_to_list);
  RUN_TEST(list_prepend_to_list);
  RUN_TEST(list_insert_item);
  RUN_TEST(list_remove_item);
  RUN_TEST(list_clear_content);
  RUN_TEST(list_contains_item);
  RUN_TEST(list_get_item);
  RUN_TEST(list_count_items);
  RUN_TEST(list_size_of_list);
  RUN_TEST(list_print_list);
  RUN_TEST(list_visit_items);

  /// Sorted list test
  RUN_TEST(sorted_list_initialize);
  RUN_TEST(sorted_list_delete_whole_sorted_list);
  RUN_TEST(sorted_list_insert_item);
  RUN_TEST(sorted_list_remove_item);
  RUN_TEST(sorted_list_clear_content);
  RUN_TEST(sorted_list_contains_item);
  RUN_TEST(sorted_list_get_item);
  RUN_TEST(sorted_list_count_items);
  RUN_TEST(sorted_list_size_of_sorted_list);
  RUN_TEST(sorted_list_print_sorted_list);
  RUN_TEST(sorted_list_visit_items);

  /// stack test
  RUN_TEST(stack_create_stack);
  RUN_TEST(stack_delete_whole_stack);
  RUN_TEST(stack_push_item);
  RUN_TEST(stack_peek_item);
  RUN_TEST(stack_pop_item);
  RUN_TEST(stack_clear_stack);
  RUN_TEST(stack_size_of_stack);
  RUN_TEST(stack_print_whole_stack);
  RUN_TEST(stack_visit_items);

  /// deque test
  RUN_TEST(deque_create_deque);
  RUN_TEST(deque_delete_deque);
  RUN_TEST(deque_enqueue_at_the_front);
  RUN_TEST(deque_dequeue_at_the_front);
  RUN_TEST(deque_peek_at_the_front);
  RUN_TEST(deque_enqueue_at_the_back);
  RUN_TEST(deque_dequeue_at_the_back);
  RUN_TEST(deque_peek_at_the_back);
  RUN_TEST(deque_clear_whole_deque);
  RUN_TEST(deque_size_of_deque);
  RUN_TEST(deque_print_deque);
  RUN_TEST(deque_visit_all_items);

  /// set test
  RUN_TEST(set_initialize);
  RUN_TEST(set_delete_whole_set);
  RUN_TEST(set_insert_item);
  RUN_TEST(set_remove_item);
  RUN_TEST(set_clear_content);
  RUN_TEST(set_contains_item);
  RUN_TEST(set_print_set);
  RUN_TEST(set_visit_items);

  /// list test(advanced)
  RUN_TEST(list_create_advanced);
  RUN_TEST(list_check_if_delete_can_handle_null);
  RUN_TEST(list_check_if_delete_can_delete_empty_list);
  RUN_TEST(list_delete_list_with_one_entry);
  RUN_TEST(list_delete_list_with_more_than_one_item);
  RUN_TEST(list_append_in_null_list);
  RUN_TEST(list_append_in_empty_list);
  RUN_TEST(list_append_in_filled_list);
  RUN_TEST(list_prepend_in_null_list);
  RUN_TEST(list_prepend_in_empty_list);
  RUN_TEST(list_prepend_in_filled_list);
  RUN_TEST(list_insert_in_null_list);
  RUN_TEST(list_insert_in_empty_list);
  RUN_TEST(list_insert_in_filled_list_at_begin);
  RUN_TEST(list_insert_in_filled_list_at_end);
  RUN_TEST(list_insert_in_filled_list_in_the_middle);
  RUN_TEST(list_insert_in_negative_position);
  RUN_TEST(list_insert_in_out_of_range_position_in_empty_list);
  RUN_TEST(list_insert_in_out_of_range_position_in_filled_list);
  RUN_TEST(list_remove_in_null_list);
  RUN_TEST(list_remove_in_empty_list);
  RUN_TEST(list_remove_at_negative_position);
  RUN_TEST(list_remove_at_out_of_range_position_in_empty_list);
  RUN_TEST(list_remove_at_out_of_range_position_in_filled_list);
  RUN_TEST(list_remove_in_filled_list_with_one_entry);/////////////////////
  RUN_TEST(list_remove_first_entry_in_filled_list_with_more_than_one_entry);
  RUN_TEST(list_remove_middle_entry_in_filled_list_with_more_than_one_entry);
  RUN_TEST(list_remove_last_entry_in_filled_list_with_more_than_one_entry);
  RUN_TEST(list_clear_null_list);
  RUN_TEST(list_clear_empty_list);
  RUN_TEST(list_clear_list_with_one_entry);
  RUN_TEST(list_clear_list_with_more_than_one_entry);
  RUN_TEST(list_contains_in_null_list);
  RUN_TEST(list_contains_in_empty_list);
  RUN_TEST(list_contains_in_filled_list_with_one_entry);
  RUN_TEST(list_contains_first_entry_in_filled_list_with_more_than_one_entry);
  RUN_TEST(list_contains_last_entry_in_filled_list_with_more_than_one_entry);
  RUN_TEST(list_contains_middle_entry_in_filled_list_with_more_than_one_entry);
  RUN_TEST(list_contains_cannot_find_item_in_list_with_one_entry);
  RUN_TEST(list_contains_cannot_find_item_in_list_with_more_than_one_entry);
  RUN_TEST(list_get_in_null_list);
  RUN_TEST(list_get_in_empty_list);
  RUN_TEST(list_get_read_first_item_in_list_with_one_entry);
  RUN_TEST(list_get_read_first_item_in_list_with_more_than_one_entry);
  RUN_TEST(list_get_read_last_item_in_list_with_more_than_one_entry);
  RUN_TEST(list_get_read_middle_item_in_list_with_more_than_one_entry);
  RUN_TEST(list_get_at_negative_position);
  RUN_TEST(list_get_at_out_of_range_position_in_empty_list);
  RUN_TEST(list_get_at_out_of_range_position_in_list_with_one_entry);
  RUN_TEST(list_get_at_out_of_range_position_in_list_with_more_than_one_entry);
  RUN_TEST(list_count_in_null_list);
  RUN_TEST(list_count_in_empty_list);
  RUN_TEST(list_count_in_list_with_one_entry_with_a_match);
  RUN_TEST(list_count_in_list_with_one_entry_with_no_match);
  RUN_TEST(list_count_in_list_with_more_than_one_entry_with_one_match);
  RUN_TEST(list_count_in_list_with_more_than_one_entry_with_multiple_matches);
  RUN_TEST(list_count_in_list_with_more_than_one_entry_but_no_match);
  RUN_TEST(list_size_in_null_list);
  RUN_TEST(list_size_in_empty_list);
  RUN_TEST(list_size_in_filled_list_with_one_entry);
  RUN_TEST(list_size_in_filled_list_with_more_than_one_entry);
  RUN_TEST(list_print_in_null_list);
  RUN_TEST(list_print_in_empty_list);
  RUN_TEST(list_print_in_list_with_one_entry);
  RUN_TEST(list_print_in_list_with_more_than_one_entry);
  RUN_TEST(list_print_check_if_stream_is_null);
  RUN_TEST(list_visit_null_list);
  RUN_TEST(list_visit_empty_list);
  RUN_TEST(list_visit_list_with_one_entry);
  RUN_TEST(list_visit_list_with_more_than_one_entry);

  /// sorted_list test(advanced)
  RUN_TEST(sorted_list_create_advanced);
  RUN_TEST(sorted_list_check_if_delete_can_handle_null);
  RUN_TEST(sorted_list_check_if_delete_can_delete_empty_list);
  RUN_TEST(sorted_list_delete_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_delete_sorted_list_with_more_than_one_item);
  RUN_TEST(sorted_list_insert_in_null_list);
  RUN_TEST(sorted_list_insert_in_empty_list);
  RUN_TEST(sorted_list_remove_in_null_list);
  RUN_TEST(sorted_list_remove_in_empty_list);
  RUN_TEST(sorted_list_remove_in_filled_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_remove_first_entry_in_filled_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_remove_middle_entry_in_filled_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_remove_last_entry_in_filled_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_clear_null_list);
  RUN_TEST(sorted_list_clear_empty_list);
  RUN_TEST(sorted_list_clear_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_clear_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_contains_in_null_list);
  RUN_TEST(sorted_list_contains_in_empty_list);
  RUN_TEST(sorted_list_contains_in_filled_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_contains_first_entry_in_filled_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_contains_last_entry_in_filled_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_contains_middle_entry_in_filled_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_contains_cannot_find_item_in_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_contains_cannot_find_item_in_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_get_in_null_list);
  RUN_TEST(sorted_list_get_in_empty_list);
  RUN_TEST(sorted_list_get_read_first_item_in_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_get_read_first_item_in_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_get_read_last_item_in_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_get_read_middle_item_in_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_count_in_null_list);
  RUN_TEST(sorted_list_count_in_empty_list);
  RUN_TEST(sorted_list_count_in_sorted_list_with_one_entry_with_a_match);
  RUN_TEST(sorted_list_count_in_sorted_list_with_one_entry_with_no_match);
  RUN_TEST(sorted_list_count_in_sorted_list_with_more_than_one_entry_with_one_match);
  RUN_TEST(sorted_list_count_in_sorted_list_with_more_than_one_entry_with_multiple_matches);
  RUN_TEST(sorted_list_count_in_sorted_list_with_more_than_one_entry_but_no_match);
  RUN_TEST(sorted_list_size_in_null_list);
  RUN_TEST(sorted_list_size_in_empty_list);
  RUN_TEST(sorted_list_size_in_filled_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_size_in_filled_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_print_in_null_list);
  RUN_TEST(sorted_list_print_in_empty_list);
  RUN_TEST(sorted_list_print_in_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_print_in_sorted_list_with_more_than_one_entry);
  RUN_TEST(sorted_list_print_check_if_stream_is_null);
  RUN_TEST(sorted_list_visit_null_list);
  RUN_TEST(sorted_list_visit_empty_list);
  RUN_TEST(sorted_list_visit_sorted_list_with_one_entry);
  RUN_TEST(sorted_list_visit_sorted_list_with_more_than_one_entry);

  /// stack test(advanced)
  RUN_TEST(stack_create_advanced);
  RUN_TEST(stack_check_if_delete_can_handle_null);
  RUN_TEST(stack_check_if_delete_can_delete_empty_stack);
  RUN_TEST(stack_delete_stack_with_one_entry);
  RUN_TEST(stack_delete_stack_with_more_than_one_item);
  RUN_TEST(stack_push_in_null_stack);
  RUN_TEST(stack_push_in_empty_stack);
  RUN_TEST(stack_push_in_filled_stack_at_begin);
  RUN_TEST(stack_pop_in_null_stack);
  RUN_TEST(stack_pop_in_empty_stack);
  RUN_TEST(stack_pop_in_filled_stack_with_one_entry);
  RUN_TEST(stack_pop_first_entry_in_filled_stack_with_more_than_one_entry);
  RUN_TEST(stack_pop_middle_entry_in_filled_stack_with_more_than_one_entry);
  RUN_TEST(stack_pop_last_entry_in_filled_stack_with_more_than_one_entry);
  RUN_TEST(stack_clear_null_stack);
  RUN_TEST(stack_clear_empty_stack);
  RUN_TEST(stack_clear_stack_with_one_entry);
  RUN_TEST(stack_clear_stack_with_more_than_one_entry);
  RUN_TEST(stack_size_in_null_stack);
  RUN_TEST(stack_size_in_empty_stack);
  RUN_TEST(stack_size_in_filled_stack_with_one_entry);
  RUN_TEST(stack_size_in_filled_stack_with_more_than_one_entry);
  RUN_TEST(stack_print_in_null_stack);
  RUN_TEST(stack_print_in_empty_stack);
  RUN_TEST(stack_print_in_stack_with_one_entry);
  RUN_TEST(stack_print_in_stack_with_more_than_one_entry);
  RUN_TEST(stack_print_check_if_stream_is_null);
  RUN_TEST(stack_visit_null_stack);
  RUN_TEST(stack_visit_empty_stack);
  RUN_TEST(stack_visit_stack_with_one_entry);
  RUN_TEST(stack_visit_stack_with_more_than_one_entry);

  /// deque test(advanced)
  RUN_TEST(deque_create_advanced);
  RUN_TEST(deque_check_if_delete_can_handle_null);
  RUN_TEST(deque_check_if_delete_can_delete_empty_deque);
  RUN_TEST(deque_delete_deque_with_one_entry);
  RUN_TEST(deque_delete_deque_with_more_than_one_item);
  RUN_TEST(deque_enqueue_front_in_null_deque);
  RUN_TEST(deque_enqueue_front_in_empty_deque);
  RUN_TEST(deque_enqueue_front_in_filled_deque_with_one_item);
  RUN_TEST(deque_enqueue_front_in_filled_deque_with_more_than_one_item);
  RUN_TEST(deque_dequeue_front_in_null_deque);
  RUN_TEST(deque_dequeue_front_in_empty_deque);
  RUN_TEST(deque_dequeue_front_in_filled_deque_with_one_entry);
  RUN_TEST(deque_dequeue_front_in_filled_deque_with_more_than_one_entry);
  RUN_TEST(deque_peek_at_the_front_advanced);
  RUN_TEST(deque_enqueue_back_in_null_deque);
  RUN_TEST(deque_enqueue_back_in_empty_deque);
  RUN_TEST(deque_enqueue_back_in_filled_deque_with_one_item);
  RUN_TEST(deque_enqueue_back_in_filled_deque_with_more_than_one_item);
  RUN_TEST(deque_dequeue_back_in_null_deque);
  RUN_TEST(deque_dequeue_back_in_empty_deque);
  RUN_TEST(deque_dequeue_back_in_filled_deque_with_one_entry);
  RUN_TEST(deque_dequeue_back_in_filled_deque_with_more_than_one_entry);
  RUN_TEST(deque_peek_at_the_back_advanced);
  RUN_TEST(deque_clear_null_deque);
  RUN_TEST(deque_clear_empty_deque);
  RUN_TEST(deque_clear_deque_with_one_entry);
  RUN_TEST(deque_clear_deque_with_more_than_one_entry);
  RUN_TEST(deque_size_in_null_deque);
  RUN_TEST(deque_size_in_empty_deque);
  RUN_TEST(deque_size_in_filled_deque_with_one_entry);
  RUN_TEST(deque_size_in_filled_deque_with_more_than_one_entry);
  RUN_TEST(deque_print_in_null_deque);
  RUN_TEST(deque_print_in_empty_deque);
  RUN_TEST(deque_print_in_deque_with_one_entry);
  RUN_TEST(deque_print_in_deque_with_more_than_one_entry);
  RUN_TEST(deque_print_check_if_stream_is_null);
  RUN_TEST(deque_visit_null_deque);
  RUN_TEST(deque_visit_empty_deque);
  RUN_TEST(deque_visit_deque_with_one_entry);
  RUN_TEST(deque_visit_deque_with_more_than_one_entry);

  /// set test(advanced)
  RUN_TEST(set_create_advanced);
  RUN_TEST(set_check_if_delete_can_handle_null);
  RUN_TEST(set_check_if_delete_can_delete_empty_list);
  RUN_TEST(set_delete_set_with_one_entry);
  RUN_TEST(set_delete_set_with_more_than_one_item);
  RUN_TEST(set_insert_in_null_list);
  RUN_TEST(set_insert_in_empty_list);
  RUN_TEST(set_remove_in_null_list);
  RUN_TEST(set_remove_in_empty_list);
  RUN_TEST(set_remove_in_filled_set_with_one_entry);
  RUN_TEST(set_remove_first_entry_in_filled_set_with_more_than_one_entry);
  RUN_TEST(set_remove_middle_entry_in_filled_set_with_more_than_one_entry);
  RUN_TEST(set_remove_last_entry_in_filled_set_with_more_than_one_entry);
  RUN_TEST(set_clear_null_list);
  RUN_TEST(set_clear_empty_list);
  RUN_TEST(set_clear_set_with_one_entry);
  RUN_TEST(set_clear_set_with_more_than_one_entry);
  RUN_TEST(set_contains_in_null_list);
  RUN_TEST(set_contains_in_empty_list);
  RUN_TEST(set_contains_in_filled_set_with_one_entry);
  RUN_TEST(set_contains_first_entry_in_filled_set_with_more_than_one_entry);
  RUN_TEST(set_contains_last_entry_in_filled_set_with_more_than_one_entry);
  RUN_TEST(set_contains_middle_entry_in_filled_set_with_more_than_one_entry);
  RUN_TEST(set_contains_cannot_find_item_in_set_with_one_entry);
  RUN_TEST(set_contains_cannot_find_item_in_set_with_more_than_one_entry);
  RUN_TEST(set_count_in_null_list);
  RUN_TEST(set_count_in_empty_list);
  RUN_TEST(set_count_in_set_with_one_entry_with_a_match);
  RUN_TEST(set_count_in_set_with_one_entry_with_no_match);
  RUN_TEST(set_count_in_set_with_more_than_one_entry_with_one_match);
  RUN_TEST(set_count_in_set_with_more_than_one_entry_with_multiple_matches);
  RUN_TEST(set_count_in_set_with_more_than_one_entry_but_no_match);
  RUN_TEST(set_size_in_null_list);
  RUN_TEST(set_size_in_empty_list);
  RUN_TEST(set_size_in_filled_set_with_one_entry);
  RUN_TEST(set_size_in_filled_set_with_more_than_one_entry);
  RUN_TEST(set_print_in_null_list);
  RUN_TEST(set_print_in_empty_list);
  RUN_TEST(set_print_in_set_with_one_entry);
  RUN_TEST(set_print_in_set_with_more_than_one_entry);
  RUN_TEST(set_print_check_if_stream_is_null);
  RUN_TEST(set_visit_null_list);
  RUN_TEST(set_visit_empty_list);
  RUN_TEST(set_visit_set_with_one_entry);
  RUN_TEST(set_visit_set_with_more_than_one_entry);

  return UNITY_END();
}
