/**
 * @file test-list.c
 * @brief Driver for list of lexems.
 **
 * Tests unitaires pour les "listes de lexems"
 */

#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


#include <pyas/all.h>
#include <unitest/unitest.h>


void queue_core() {
  test_suite("Basic tests for queue module");

  queue_t q = queue_new();
  test_assert(NULL == q, "A new queue is born");
  test_assert(queue_empty(q), "A new queue is empty");

  
  chargroup_t obj1 = chargroup_new();
  chargroup_add_char(obj1,'a');
  chargroup_set_operator(obj1,OPERATOR_PLUS);

    
  chargroup_t obj2 = chargroup_new();
  chargroup_add_char(obj2,'a');
  chargroup_set_operator(obj2,OPERATOR_PLUS);

    
  chargroup_t obj3 = chargroup_new();
  chargroup_add_char(obj3,'a');
  chargroup_set_operator(obj3,OPERATOR_PLUS);

  q = enqueue(q, obj1);
  test_assert(q->next == q, "The queue born from an empty queue points to itself");
  test_assert(chargroup_has_char(q->content, 'a'), "The queue contains the correct char");
  test_assert(!chargroup_has_char(q->content, 'b'), "The queue contains the correct char");
  test_oracle_start(stdout);
  chargroup_print(q->content);
  test_oracle_check("Printing a chargroup with + operator", "One in \"a\", one or more times.");

  list_t l = list_new();
  q = enqueue(q, obj2);
  q = enqueue(q, obj3);
  l = queue_to_list(q);
  test_assert(!list_is_empty( l ), "A list generated from a queue is not empty" );
  test_assert(3== list_length( l ), "The generated list has the right size" );
  test_assert(chargroup_has_char((chargroup_t)list_first(l), 'a'), "Insertion order is OK" );
  test_assert(chargroup_has_char((chargroup_t)((l->next)->content), 'a'), "Insertion order is OK" );


  list_delete(l,chargroup_delete_cb);
}


int main(int argc, char *argv[]) {
  unit_test(argc, argv);
  queue_core();
  exit(EXIT_SUCCESS);
}
