/**
 * @file test-list.c
 * @brief Driver for list of lexems.
 *
 * Tests unitaires pour les "listes de lexems"
 */

#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


#include <pyas/chargroup.h>
#include <unitest/unitest.h>

void chargroup_core() {
  test_suite("Core tests for module chargroup");

  chargroup_t cg = NULL;

  test_abort(chargroup_print(NULL), "Printing a NULL chargroup aborts");

  cg = chargroup_new();
  test_assert(NULL != cg, "A new chargroup is not null");
  test_assert(!chargroup_has_char(cg, 'a'), "A new chargroup has no char");
  test_assert(!chargroup_has_char(cg, '#'), "A new chargroup has no char");

  chargroup_add_char(cg, 'b');
  test_assert(!chargroup_has_char(cg, 'a'), "adding a char is OK");
  test_assert(chargroup_has_char(cg, 'b'), "adding a char is OK");

  test_oracle_start(stdout);
  chargroup_print(cg);
  test_oracle_check("Printing a chargroup with one char is OK", "One in \"b\", one time.");

  chargroup_add_char(cg, 'a');
  chargroup_add_char(cg, '*');
  chargroup_add_char(cg, '1');
  chargroup_add_char(cg, '\\'); // le caractère anti-slash
  chargroup_add_char(cg, '.');
  chargroup_add_char(cg, '\n');
  chargroup_add_char(cg, '%');
  chargroup_add_char(cg, '"');

  chargroup_set_operator(cg, OPERATOR_STAR);

  test_assert(chargroup_has_char(cg, 'a'), "can set a char in a chargroup #3");
  test_assert(chargroup_has_char(cg, '1'), "can set a char in a chargroup #4");
  test_assert(chargroup_has_char(cg, '*'), "can set a char in a chargroup #5");
  test_assert(chargroup_has_char(cg, '.'), "can set a char in a chargroup #6");
  test_assert(chargroup_has_char(cg, '\\'), "can set a char in a chargroup #7");
  test_assert(!chargroup_has_char(cg, '0'), "can set a char in a chargroup #8");
  test_assert(chargroup_has_char(cg, '%'), "can set a char in a chargroup #8");
  test_assert(chargroup_has_char(cg, '"'), "can set a char in a chargroup #8");
  test_assert(chargroup_get_operator(cg) == OPERATOR_STAR, "can setup * operator");

  test_oracle_start(stdout);
  chargroup_print(cg);
  test_oracle_check("Can print a chargoup with multiple chars", "One in \"\\n\"%%*.1\\ab\", zero or more times.");

  chargroup_add_all_chars(cg);

  test_oracle_start(stdout);
  chargroup_print(cg);
  test_oracle_check("Can print a chargoup with all chars - op *", "One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", zero or more times.");

  // tests for ? operator
  chargroup_t cg_q = chargroup_new();
  chargroup_add_char(cg_q, 'x');
  chargroup_set_operator(cg_q, OPERATOR_QUESTION);

  test_assert(chargroup_get_operator(cg_q) == OPERATOR_QUESTION, "Can setup ? operator");

  test_oracle_start(stdout);
  chargroup_print(cg_q);
  test_oracle_check("Printing a chargroup with ? operator", "One in \"x\", zero or one time.");

  // tests for + operator
  chargroup_t cg_p = chargroup_new();
  chargroup_add_char(cg_p, 'y');
  chargroup_set_operator(cg_p, OPERATOR_PLUS);

  test_assert(chargroup_get_operator(cg_p) == OPERATOR_PLUS, "Can setup + operator");

  test_oracle_start(stdout);
  chargroup_print(cg_p);
  test_oracle_check("Printing a chargroup with + operator", "One in \"y\", one or more times.");

  //test for chargroup_add_list and chargroup_has_list
  chargroup_t cg_list = chargroup_new();
  chargroup_add_list(cg_list, "abc123");
  test_assert(chargroup_has_char(cg_list, 'a'), "List contains 'a'");
  test_assert(chargroup_has_char(cg_list, 'b'), "List contains 'b'");
  test_assert(chargroup_has_char(cg_list, '1'), "List contains '1'");
  test_assert(!chargroup_has_char(cg_list, 'x'), "List does not contain 'x'");

  test_oracle_start(stdout);
  chargroup_print(cg_list);
  test_oracle_check("Printing a chargroup with a list", "One in \"123abc\", one time.");

  test_assert(chargroup_has_list(cg_list, "abc123"), "List fully contains 'abc123'");
  test_assert(!chargroup_has_list(cg_list, "xyz"), "List does not contain 'xyz'");
  test_assert(chargroup_has_list(cg_list, "1a"), "List contains '1a'");
  test_assert(!chargroup_has_list(cg_list, "1x"), "List does not contain '1x'");

  //test for combinaison de crochet et operateur
  chargroup_t cg_combo = chargroup_new();
  chargroup_add_list(cg_combo, "xyz");
  chargroup_set_operator(cg_combo, OPERATOR_PLUS);

  test_assert(chargroup_has_char(cg_combo, 'x'), "Combo contains 'x'");
  test_assert(chargroup_has_char(cg_combo, 'z'), "Combo contains 'z'");
  test_assert(chargroup_has_list(cg_combo, "xyz"), "List fully contains 'xyz'");
  test_assert(!chargroup_has_list(cg_combo, "abc"), "List does not contain 'abc'");
  test_assert(chargroup_has_list(cg_combo, "xz"), "List contains 'xz'");
  test_assert(!chargroup_has_list(cg_combo, "1x"), "List does not contain '1x'");
  test_assert(chargroup_get_operator(cg_combo) == OPERATOR_PLUS, "Combo operator is +");

  test_oracle_start(stdout);
  chargroup_print(cg_combo);
  test_oracle_check("Printing a chargroup with list and + operator", "One in \"xyz\", one or more times.");

  chargroup_delete(cg);
  chargroup_delete(cg_q); 
  chargroup_delete(cg_p);
  chargroup_delete(cg_list);
  chargroup_delete(cg_combo);


  //test "c1-c2"
  chargroup_t cg2 = NULL;

  cg2 = chargroup_new();
  test_assert(NULL != cg2, "A new chargroup is not null");

  chargroup_add_all_chars_between(cg2, 'a','f');
  test_assert(chargroup_has_all_chars_between(cg2,'a','f'),"can set a succession of chars in a chargroup");
  test_assert(!chargroup_has_all_chars_between(cg2,'h','j'),"can set a succession of chars in a chargroup");

  test_oracle_start(stdout);
  chargroup_print(cg2);
  test_oracle_check("Printing a chargroup with a -", "One in \"abcdef\", one time.");
  
  chargroup_delete(cg2);

  //test chapeau-----------------------------------------------------------------------
  test_suite("Testing chapeau operator");
  chargroup_t cg_chapeau = chargroup_new(); //nouveau chargroup
  
  chargroup_add_all_chars_between(cg_chapeau, 'a', 'z'); //ajouter a-z
  chargroup_add_char(cg_chapeau, '\n'); //ajouterun saut de ligne
  
  test_oracle_start(stdout);
  chargroup_print(cg_chapeau);
  test_oracle_check("Before applying chapeau", "One in \"\\nabcdefghijklmnopqrstuvwxyz\", one time.");

  //activer le chapeau et teste
  chargroup_set_chapeau(cg_chapeau, 1);
  test_assert(cg_chapeau->chapeau == 1, "Chapeau operator activated correctly");

  chargroup_inverse(cg_chapeau); //inverser les caractères
  
  for (int i = 0; i < 128; i++) {
    printf("Character %c (%d): %d\n", i, i, cg_chapeau->set[i]);
  }

  test_oracle_start(stdout);
  chargroup_chapeau_print(cg_chapeau);
  test_oracle_check("After applying chapeau", "One in \"€€€€€€€€€\\t€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`{|}~€\", one time.");

  //vérification des caractères exclus
  test_assert(!chargroup_has_char(cg_chapeau, 'a'), "'a' should not be in the set after inversion");
  test_assert(!chargroup_has_char(cg_chapeau, 'z'), "'z' should not be in the set after inversion");
  test_assert(!chargroup_has_char(cg_chapeau, '\n'), "'\\n' should not be in the set after inversion");
  test_assert(chargroup_has_char(cg_chapeau, '@'), "'@' should be in the set after inversion");
  test_assert(chargroup_has_char(cg_chapeau, ' '), "' ' (space) should be in the set after inversion");

  chargroup_delete(cg_chapeau);

  chargroup_delete(cg2);
}





int main(int argc, char *argv[]) {
  unit_test(argc, argv);
  chargroup_core();
  exit(EXIT_SUCCESS);
}
