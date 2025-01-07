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


#include <pyas/all.h>
#include <unitest/unitest.h>

// EXAMPLES :


void test_re_read_basic() {
  test_suite( "Basic tests for function re_read" );

  list_t l = nil;
  l = re_read("a+b");
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Can print a non-empty list", "One in \"a\", one or more times.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);
}

void test_re_read_single_chargroup( ) {
  test_suite( "Tests for function re_read when having a single chargroup" );

}

int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );

  test_re_read_basic( );

  test_re_read_single_chargroup( );

  exit( EXIT_SUCCESS );
}
