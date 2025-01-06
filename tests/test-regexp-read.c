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


void test_re_read_basic( ) {
  test_suite( "Basic tests for function re_read" );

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
