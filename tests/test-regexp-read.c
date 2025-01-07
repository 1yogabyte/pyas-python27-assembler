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
    test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
    test_oracle_start( stdout );
    re_print(l);
    test_oracle_check( "Print a", "One in \"a\", one time.");
    list_delete(l, chargroup_delete_cb);

}

void test_re_read_single_chargroup( ) {
  test_suite( "Tests for function re_read when having a single chargroup" );

  list_t l = nil;

  test_suite("Test a*b");
  char *regexp1 = "a*b";
  l = re_read(regexp1);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a*b", "One in \"a\", zero or more times.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a+b");
  char *regexp2 = "a+b";
  l = re_read(regexp2);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a+b", "One in \"a\", one or more times.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a?b");
  char *regexp3 = "a?b";
  l = re_read(regexp3);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a?b", "One in \"a\", zero or one time.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a.b");
  char *regexp4 = "a.b";
  l = re_read(regexp4);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 3 , "Liste a une longueur de 3");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a.b", "One in \"a\", one time.One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.One in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a*b.c*def");
  char *regexp5 = "a*b.c*def";
  l = re_read(regexp5);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 7 , "Liste a une longueur de 7");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a*b.c*def", "One in \"a\", zero or more times.One in \"b\", one time.One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.One in \"c\", zero or more times.One in \"d\", one time.One in \"e\", one time.One in \"f\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a*b\\.c\\*def");
  char *regexp6 = "a*b\\.c\\*def";
  l = re_read(regexp6);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 8 , "Liste a une longueur de 8");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a*b\\.c\\*def", "One in \"a\", zero or more times.One in \"b\", one time.One in \".\", one time.One in \"c\", one time.One in \"*\", one time.One in \"d\", one time.One in \"e\", one time.One in \"f\", one time.");
  list_delete(l, chargroup_delete_cb);

}

void test_re_read_invalid(){

  list_t l = nil;

  test_suite("Test *a");
  l = re_read("*a");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test ?a");
  l = re_read("?a");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a+?");
  l = re_read("a+?");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test +");
  l = re_read("+");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);
}

void test_crochet ( ) {
  test_suite( "Tests for function re_read when having a single chargroup" );

  list_t l = nil;

  test_suite("Test [a]");
  char *regexp1 = "[a]";
  l = re_read(regexp1);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [a]", "One in \"a\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [a-e]");
  char *regexp2 = "[a-e]";
  l = re_read(regexp2);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [a-e]", "One in \"abcde\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [0-9]");
  char *regexp3 = "[0-9]";
  l = re_read(regexp3);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [0-9]", "One in \"0123456789\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [abjd]");
  char *regexp4 = "[abjd]";
  l = re_read(regexp4);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [abjd]", "One in \"abdj\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [abc]*");
  char *regexp5 = "[abc]*";
  l = re_read(regexp5);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [abc]*", "One in \"abc\", zero or more times.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [abc]+[bc]");
  char *regexp6 = "[abc]+[bc]";
  l = re_read(regexp6);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [abc]+[bc]", "One in \"abc\", one or more times.One in \"bc\", one time.");
  list_delete(l, chargroup_delete_cb);
}


void test_crochet_invalid(){
  
  list_t l = nil;

  test_suite("Test [");
  l = re_read("[");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [abc");
  l = re_read("[abc");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test abc]");
  l = re_read("abc]");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a[b*");
  l = re_read("a[b*");
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);
}

int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );

  test_re_read_basic();

  test_re_read_single_chargroup();

  test_re_read_invalid();

  // test_crochet();

  // test_crochet_invalid();

  exit( EXIT_SUCCESS );
}
