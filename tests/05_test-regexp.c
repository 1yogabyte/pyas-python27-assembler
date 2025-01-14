/**
 * @file test-regexp.c
 * @author François Cayre <cayre@uvolante.org>
 * @brief Unit tests for regexps.
 *
 * Unit tests for regexps.
 */

#include <pyas/all.h>
#include <unitest/unitest.h>

/*

  The purpose of this file is to get you started for testing your regexp engine.

  From a purely combinatorial perspective, designing an exhaustive set of tests
  for regexp matching is impossible because (1) a regexp implements a
  deterministic finite automaton and (2) the size of the set of C-strings is:
  $$\sum_{i=1}^{2^48} 256^i$$
  (on an amd64 machine, just like the one you are probably using right now).

  That's the main reason why we shall focus on positive tests below.

  Yet, your little regexp engine will be constructed by *incrementally* adding
  support for various operators: we tell you how to match a constant regexp (one
  that does not contain any regexp operator) and a regexp containing `.` and/or
  `*` operators -- and you will add support for regexp operators `+` and `?`,
  etc.

  Also, remember that we are only supposed to match a regexp against the *start*
  of `source`!

  Now we need some systematic way of writing our tests for the operators. We
  propose the following strategy:
  - First we ensure core positive/negative properties of an operator (e.g., `*`
    operator must have a preceding char, etc.),
  - Then we ensure its behaviour is correct whether it appears (1) at the
    beginning, (2) in the middle, and (3) at the end of a regexp.

  Then it remains to test the behaviour of the legal combinations that were not
  covered by the above. In the present situation with the sole `.` and `*`
  operators available, the only remaining, uncovered legal combination is `.*`.

  That's because `*.` should have been covered in the tests above by "continuity
  by concatenation" (between a regexp that ends in `*` and another that starts
  in `.`), but `.*` was not tested already as the operators were tested
  separately and `*` refers to its preceding character.

  This gives us a blueprint for our testing strategy:
  1. pre/post-conditions;
  2. constant regexps;
  3. regexps containing `.`;
  4. regexps containing `*`;
  5. regexps containing `.*`.


  Obviously, any extension of these tests should be *justified* along the same
  lines. Similarly, the logic of any new group of tests for any new module
  should be *justified* in some way.

*/

static void re_pre_post( void ) {
  /* No relevant post-condition was identified, except return values. */

  char      *end;
  int error = 0;
  list_t regexp = re_read("", &error);

  test_suite( "Interface robustness" );

  test_assert( !re_match( NULL, NULL, &end, list_length(regexp), &error ),
               "Matching fails when source is NULL" );

  test_assert(  re_match( NULL, "a", &end, list_length(regexp), &error ),
                "The NULL regexp always matches" );

  test_assert(  re_match( regexp, "a", &end, list_length(regexp), &error ),
                "The empty regexp always matches" );

  test_assert(  re_match( regexp, "a", NULL, list_length(regexp), &error ),
                "Parameter `end` is optional" );

  regexp = re_read("a", &error);

  test_assert( !re_match( regexp, NULL, &end, list_length(regexp), &error ),
               "Matching fails when source is NULL even with a valid regexp" );

  list_delete(regexp, chargroup_delete_cb);
}

static void re_constant( void ) {
  char      *end;
  int error = 0;

  test_suite( "Constant regexps" );

  list_t regexp = re_read("abc", &error);
  test_assert( !re_match( regexp, "ab", NULL, list_length(regexp), &error ),
               "The whole regexp must match" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("a", &error);
  test_assert(  re_match( regexp, "abc", &end, list_length(regexp), &error ),
                "Can match a single char" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bc" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("ab", &error);
  test_assert(  re_match( regexp, "abc", &end, list_length(regexp), &error ),
                "Can match prefix string" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "c" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("abc", &error);
  test_assert(  re_match( regexp, "abc", &end, list_length(regexp), &error ),
                "Can match last string" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is empty", "" );

  list_delete(regexp, chargroup_delete_cb);
}

static void re_dot( void ) {
  char      *end;
  int error = 0;

  test_suite( "`.` core properties" );

  list_t regexp = re_read(".", &error);
  test_assert( !re_match( regexp, "", NULL, list_length(regexp), &error ),
               "The empty source does *not* match `.`" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read(".", &error);
  test_assert(  re_match( regexp, "z", NULL, list_length(regexp), &error ) && re_match( regexp, "abc", &end, list_length(regexp), &error ),
                "Any character matches `.`" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bc" );

  list_delete(regexp, chargroup_delete_cb);

  test_suite( "`.` continuity" );

  regexp = re_read(".ip", &error);
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `.` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("z.p", &error);
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `.` inside regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("zi.", &error);
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `.` at end of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);

  return;
}

static void re_star( void ) {
  char      *end;
  int error = 0;

  test_suite( "`*` core properties" );

  list_t regexp = re_read("*", &error);
  test_suite("Test *");
  test_assert( !re_match( regexp, "aaaa", &end, list_length(regexp), &error ),
               "Cannot match `*` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaa" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("a**", &error);
  test_assert( !re_match( regexp, "aaaabb", &end, list_length(regexp), &error ),
               "Cannot match `*` without preceding char" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaabb" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("a*", &error);
  test_assert(  re_match( regexp, "", NULL, list_length(regexp), &error ),
                "Cannot match the empty source" );

  test_assert(  re_match( regexp, "baaaaa", &end, list_length(regexp), &error ),
                "Can match zero character" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "baaaaa" );

  test_assert(  re_match( regexp, "abb", &end, list_length(regexp), &error ),
                "Can match one character" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );

  test_assert(  re_match( regexp, "aaaaaaabb", &end, list_length(regexp), &error ),
                "Can match several characters" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );

  list_delete(regexp, chargroup_delete_cb);

  test_suite( "`*` continuity" );

  regexp = re_read("z*ip", &error);  
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `*` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( " And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("zi*p", &error);
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `*` inside regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("zip*", &error);
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `*` at end of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);

  return;
}

static void re_dot_star( void ) {
  char      *end;
  int error = 0;

  test_suite( "`.*` properties" );

  list_t regexp = re_read(".*", &error);
  test_assert(  re_match( regexp, "", &end, list_length(regexp), &error ) && !*end,
                "`.*` matches the empty string" );

  test_assert(  re_match( regexp, "any string ;-)", &end, list_length(regexp), &error ) && !*end,
                "[Theorem] `.*` is the set of finite strings" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("abc.*", &error);
  test_assert(  re_match( regexp, "abcdef", &end, list_length(regexp), &error ) && !*end,
                "`prefix.*` can match any prefix" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read(".*def", &error);
  test_assert(  re_match( regexp, "abcdef", &end, list_length(regexp), &error ) && !*end,
                "`.*suffix` can match any suffix" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("abc.*def", &error);
  test_assert(  re_match( regexp, "abcABSORBMEdefend", &end, list_length(regexp), &error ),
                "[Corollary] `.*` is absorbant" );

  test_oracle_start( stdout );
  printf( "%s" , end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);
}

static void re_question( void ) {
  char      *end;
  int error = 0;

  test_suite( "`?` core properties" );

  list_t regexp = re_read("?", &error);
  test_assert( !re_match( regexp, "aaaa", &end, list_length(regexp), &error ),
               "Cannot match `?` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaa" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("a??", &error);
  test_assert( !re_match( regexp, "aaaabb", &end, list_length(regexp), &error ),
               "Cannot match `?` without preceding char" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaabb" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("a?", &error);
  test_assert(  re_match( regexp, "", NULL, list_length(regexp), &error ),
                "Can match the empty source" );

  test_assert(  re_match( regexp, "baaaaa", &end, list_length(regexp), &error ),
                "Can match zero character" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "baaaaa" );

  test_assert(  re_match( regexp, "abb", &end, list_length(regexp), &error ),
                "Can match one character" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );

  list_delete(regexp, chargroup_delete_cb);
}

static void re_plus ( void ) {
  char      *end;
  int error = 0;

  test_suite( "`+` core properties" );

  list_t regexp = re_read("+", &error);
  test_assert( !re_match( regexp, "aaaa", &end, list_length(regexp), &error ),
               "Cannot match `+` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaa" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("a++", &error);
  test_assert( !re_match( regexp, "aaaabb", &end, list_length(regexp), &error ),
               "Cannot match `+` without preceding char" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaabb" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("a+", &error);
  test_assert(  !re_match( regexp, "", NULL, list_length(regexp), &error ),
                "Cannot match the empty source" );

  test_assert(  !re_match( regexp, "baaaaa", &end, list_length(regexp), &error ),
                "Can match zero character" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "baaaaa" );

  test_assert(  re_match( regexp, "abb", &end, list_length(regexp), &error ),
                "Can match one character" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );

  test_assert(  re_match( regexp, "aaaaaaabb", &end, list_length(regexp), &error ),
                "Can match several characters" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );

  list_delete(regexp, chargroup_delete_cb);

  test_suite( "`+` continuity" );

  regexp = re_read("z+ip", &error);
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `+` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( " And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("zi+p", &error);
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `+` inside regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);

  regexp = re_read("zip+", &error);
  test_assert(  re_match( regexp, "zipend", &end, list_length(regexp), &error ),
                "Can match `+` at end of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(regexp, chargroup_delete_cb);
}

int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );

  re_pre_post();
  re_constant();
  re_dot();
  re_star();
  re_dot_star();
  re_question();
  re_plus();

  exit( EXIT_SUCCESS );
}
