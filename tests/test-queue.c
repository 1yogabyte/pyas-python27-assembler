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

  
  chargroup_t obj = chargroup_new();
  chargroup_add_char(obj,'a');
  chargroup_set_operator(obj,OPERATOR_PLUS);

  queue_t new = enqueue(q, obj);
  test_assert(new->next == new, "The queue born from an empty queue points to itself");
  test_assert(chargroup_has_char(new->content, 'a'), "The queue contains the correct char");
  test_assert(!chargroup_has_char(new->content, 'b'), "The queue contains the correct char");
  test_oracle_start(stdout);
  chargroup_print(new->content);
  test_oracle_check("Printing a chargroup with + operator", "One in \"a\", one or more times.");

  list_t l = list_new();
  queue_t qc = queue_new();
  int x = 5;
  void* op1 = &x; 
  qc = enqueue(qc, op1);
  int y = 6;
  void* op2 = &y;
  qc = enqueue(qc, op2);
  l = queue_to_list(qc);
  test_assert(!list_is_empty( l ), "A list generated from a queue is not empty" );

  test_assert(2== list_length( l ), "The generated list has the right size" );
  test_assert(5 == *(int*)list_first( l ), "Insertion order is OK" );
  test_assert(6 == *(int*)((l->next)->content), "Insertion order is OK" );

  queue_delete(q,chargroup_delete_cb);  
  test_assert(!q, "A queue of chargroup is well deleted");

}


int main(int argc, char *argv[]) {
  unit_test(argc, argv);
  queue_core();
  exit(EXIT_SUCCESS);
}
