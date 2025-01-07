/**
 * @file test-list.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief Driver for list of lexems.
 *
 * Tests unitaires pour les "listes de lexems"
 */

#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pyas/queue.h>


#include <pyas/all.h>


#include <pyas/regexp.h>
#include <unitest/unitest.h>

// EXAMPLES :


void test_re_read_basic( ) {
  test_suite( "Basic tests for function re_read" );
  char *simple_regexp = "a";
    list_t result = re_read(simple_regexp);
    assert(result != NULL);


    assert(list_length(result) == 1);

    printf("Test 1: single character 'a' passed.\n");
    re_print(result);

    list_delete(result, chargroup_delete_cb);

}

void test_re_read_single_chargroup( ) {
  test_suite( "Tests for function re_read when having a single chargroup" );
   char *star_regexp = "a*";
    list_t result = re_read(star_regexp);
    assert(result != NULL);
    assert(list_length  (result) == 1);

    printf("Test 2: single group 'a*' passed.\n");
    re_print(result);

    list_delete(result,chargroup_delete_cb);
    // Cas 3: Expression régulière avec 'a*' suivi de 'b' (2 groupes)
  char *regexp3 = "a*b";
  list_t result3 = re_read(regexp3);
  assert(result3 != NULL);
  assert(list_length(result3) == 2);
  printf("Test 3: group 'a*' followed by 'b' passed.\n");
  re_print(result3);
  list_delete(result3, chargroup_delete_cb);

  // Cas 4: Expression régulière avec 'a*b' suivi de '.c*' puis 'def' (7 groupes)
  char *regexp4 = "a*b.c*def";
  list_t result4 = re_read(regexp4);
  assert(result4 != NULL);



  assert(list_length(result4) == 7);
  printf("Test 4: complex group 'a*b.c*def' passed.\n");
  re_print(result4);
  list_delete(result4, chargroup_delete_cb);

  // Cas 5: Expression régulière avec échappement, 'a*b\.c\*def' (8 groupes)
  char *regexp5 = "a*b\\.c\\*def";
  list_t result5 = re_read(regexp5);
  assert(result5 != NULL);
  assert(list_length(result5) == 9);
  printf("Test 5: escaped characters 'a*b\\.c\\*def' passed.\n");
  re_print(result5);
  list_delete(result5, chargroup_delete_cb);
  //cas 6: expréssion non réguliere:
  char *regexp6 = "*a";
  list_t result6 = re_read(regexp6);
  assert(list_is_empty(result6));
  printf("Test6: escaped characters '*a'  not passed it is not a regexp.\n");
  re_print(result6);
  list_delete(result6, chargroup_delete_cb);
}



int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );

  test_re_read_basic( );

  test_re_read_single_chargroup( );

  exit( EXIT_SUCCESS );
}
