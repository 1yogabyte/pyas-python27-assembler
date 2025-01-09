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
    int error = 0;
    l = re_read("a", &error);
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
  int error = 0;
  test_suite("Test a*b");
  char *regexp1 = "a*b";
  l = re_read(regexp1, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a*b", "One in \"a\", zero or more times.\nOne in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a+b");
  char *regexp2 = "a+b";
  l = re_read(regexp2, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a+b", "One in \"a\", one or more times.\nOne in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a?b");
  char *regexp3 = "a?b";
  l = re_read(regexp3, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a?b", "One in \"a\", zero or one time.\nOne in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a.b");
  char *regexp4 = "a.b";
  l = re_read(regexp4, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 3 , "Liste a une longueur de 3");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a.b", "One in \"a\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.\nOne in \"b\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a*b.c*def");
  char *regexp5 = "a*b.c*def";
  l = re_read(regexp5, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 7 , "Liste a une longueur de 7");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a*b.c*def", "One in \"a\", zero or more times.\nOne in \"b\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.\nOne in \"c\", zero or more times.\nOne in \"d\", one time.\nOne in \"e\", one time.\nOne in \"f\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a*b\\.c\\*def");
  char *regexp6 = "a*b\\.c\\*def";
  l = re_read(regexp6, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 8 , "Liste a une longueur de 8");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print a*b\\.c\\*def", "One in \"a\", zero or more times.\nOne in \"b\", one time.\nOne in \".\", one time.\nOne in \"c\", one time.\nOne in \"*\", one time.\nOne in \"d\", one time.\nOne in \"e\", one time.\nOne in \"f\", one time.");
  list_delete(l, chargroup_delete_cb);

}


void test_crochet ( ) {
  test_suite( "Tests for function re_read when having a single chargroup" );

  list_t l = nil;
  int error = 0;
  test_suite("Test [a]");
  char *regexp1 = "[a]";
  l = re_read(regexp1, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [a]", "One in \"a\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [a-e]");
  char *regexp2 = "[a-e]";
  l = re_read(regexp2, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [a-e]", "One in \"abcde\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [0-9]");
  char *regexp3 = "[0-9]";
  l = re_read(regexp3, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [0-9]", "One in \"0123456789\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [abjd]");
  char *regexp4 = "[abjd]";
  l = re_read(regexp4, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [abjd]", "One in \"abdj\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [abc]*");
  char *regexp5 = "[abc]*";
  l = re_read(regexp5, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [abc]*", "One in \"abc\", zero or more times.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [abc]+[bc]");
  char *regexp6 = "[abc]+[bc]";
  l = re_read(regexp6, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [abc]+[bc]", "One in \"abc\", one or more times.\nOne in \"bc\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [a-zA-Z]");
  char *regexp7 = "[a-zA-Z]";
  l = re_read(regexp7, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [a-zA-Z]", "One in \"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [0-9a-fA-F]");
  char *regexp8 = "[0-9a-fA-F]";
  l = re_read(regexp8, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [0-9a-fA-F]", "One in \"0123456789ABCDEFabcdef\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [\\+\\-]?[0-9]+");
  char *regexp9 = "[\\+\\-]?[0-9]+";
  l = re_read(regexp9, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 2 , "Liste a une longueur de 2");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [\\+\\-]?[0-9]+", "One in \"+-\", zero or one time.\nOne in \"0123456789\", one or more times.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [a\\-c]");
  char *regexp10 = "[a\\-c]";
  l = re_read(regexp10, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print [a\\-c]", "One in \"-ac\", one time.");
  list_delete(l, chargroup_delete_cb);


}


void test_chapeau( ) {
  test_suite( "Tests for function re_read when having a single chargroup" );

  list_t l = nil;
  int error = 0;
  test_suite("Test ^a");
  char *regexp1 = "^a";
  l = re_read(regexp1, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print ^a", "One not in \"a\", one time.");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test ^[abcd]");
  char *regexp2 = "^[abcd]";
  l = re_read(regexp2, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print ^[abcd]", "One not in \"abcd\", one time.");
  list_delete(l, chargroup_delete_cb);


  test_suite("Test ^[a-c]");
  char *regexp3 = "^[a-c]";
  l = re_read(regexp3, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 1 , "Liste a une longueur de 1");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print ^[a-c]", "One not in \"abc\", one time.");
  list_delete(l, chargroup_delete_cb);

}

void test_chapeau_complexe (){

  list_t l = nil;
  int error = 0;
  test_suite("Test ^[a-f\\-q-w\\+]+q^t*[x]");
  char *regexp4 = "^[a-f\\-q-w\\+]+q^t*[x]";
  l = re_read(regexp4, &error);
  test_assert(!nilp(l) , "Liste n'est pas null");
  test_assert(list_length(l) == 4 , "Liste a une longueur de 4");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check( "Print ^[a-f\\-q-w\\+]+q^t*[x]", "One not in \"+-abcdefqrstuvw\", one or more times.\nOne in \"q\", one time.\nOne not in \"t\", zero or more times.\nOne in \"x\", one time.");
  list_delete(l, chargroup_delete_cb);

}

void test_cas_particuliers(){

  list_t l = nil;
  int error = 0;
  test_suite("Test [abc]d-g]");
  l = re_read("[abc]d-g]", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a\\*");
  l = re_read("a\\*", &error);
  test_assert(!nilp(l) , "Liste est not null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print a\\", "One in \"a\", one time.\nOne in \"*\", one time.");
  list_delete(l, chargroup_delete_cb);

}

void test_re_read_invalid(){

  list_t l = nil;
  int error = 0;
  test_suite("Test +");
  l = re_read("+", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test ?");
  l = re_read("?", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test *");
  l = re_read("*", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test ^");
  l = re_read("^", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test *a");
  l = re_read("*a", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test ?a");
  l = re_read("?a", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a+?");
  l = re_read("a+?", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test ^o^");
  l = re_read("^o^", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test STORE-DASH");
  l = re_read("STORE-DASH", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

    test_suite("Test [");
  l = re_read("[", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [abc");
  l = re_read("[abc", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test abc]");
  l = re_read("abc]", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a[b*");
  l = re_read("a[b*", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test [[ac]");
  l = re_read("[[ac]", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a++");
  l = re_read("a++", &error);
  test_assert(nilp(l) , "Liste est null");
  test_oracle_start( stdout );
  re_print(l);
  test_oracle_check("Print empty list for invalid expression", "");
  list_delete(l, chargroup_delete_cb);

  test_suite("Test a??");
  l = re_read("a??", &error);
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

  test_crochet();

  test_chapeau();

  test_chapeau_complexe();

  test_cas_particuliers();

  test_re_read_invalid();

  exit( EXIT_SUCCESS );
}
