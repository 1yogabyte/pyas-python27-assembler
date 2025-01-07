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




void test_re_read_basic( ) {
  test_suite( "Basic tests for function re_read" );

    list_t l = nil;

    l = re_read("a");
    test_assert(!nilp(l) , "Liste n'est pas null");
    test_oracle_start( stdout );
    re_print(l);
    test_oracle_check( "Can print a non-empty list", "One in \"a\", one time.");
    list_delete(l, chargroup_delete_cb);

}

void test_re_read_single_chargroup( ) {
  test_suite( "Tests for function re_read when having a single chargroup" );

  list_t l = nil;

  l = re_read("a*b");
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Can print a non-empty list", "One in \"a\", zero or more times.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  l = re_read("a+b");
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Can print a non-empty list", "One in \"a\", one or more times.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  l = re_read("a?b");
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Can print a non-empty list", "One in \"a\", zero or one time.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  l = re_read("a.b");
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Can print a non-empty list", "One in \"a\", one time.One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

}

void test_re_read_invalid(){

  list_t l = nil;

  l = re_read("*a");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  l = re_read("?a");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  l = re_read("a+?");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  l = re_read("+");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);
}



int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );

  test_re_read_basic( );

  test_re_read_single_chargroup( );

  test_re_read_invalid();

  exit( EXIT_SUCCESS );
}
