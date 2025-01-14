#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


#include <pyas/lexem.h>
#include <unitest/unitest.h>

void core_test_lexem() {
  test_suite("Test des fonctions lexem");

  lexem_t lex  = NULL;

  //test_abort(lexem_print(NULL), "Printing a NULL lexem abort");

  lex = lexem_new("IDENTIFIER", "my_var", 1, 0);


  char* tp = "IDENTIFIER";
  char *val = "my_var"; 

    
  test_assert(lex != NULL, "lexem_new creates a valid lexem");

  test_assert(strcmp(lexem_get_type(lex), tp)==0, "The lexem type is well extracted");
  test_assert(lexem_type(lex, tp), "The lexem has the right type");
  test_assert(lexem_type_strict(lex, tp), "The lexem has the right strict type");

  test_assert(strcmp(lexem_get_value(lex), val)==0, "The lexem value is well extracted");
  test_assert(lexem_value(lex, val), "The lexem has the right value");
  test_assert(lexem_value_strict(lex, val), "The lexem has the right strict value");

  test_assert(lexem_get_line(lex) == 1, "The lexem has the right line coordinate");
  test_assert(lexem_get_column(lex) == 0, "The lexem has the right column coordinate");
  

    
  test_oracle_start(stdout);
  lexem_print(lex);
  test_oracle_check("The lexem is printed correctly","[1:0:IDENTIFIER] my_var");
 
  lexem_delete(lex);  
  // Ajouter des lexèmes à la liste
   list_t lexems = NULL;
    lexem_t blank_lexem = lexem_new("blank", "", 0, 0);
    lexem_t comment_lexem = lexem_new("comment", "# Commentaire", 1, 0);
    lexem_t valid_lexem = lexem_new("IDENTIFIER", "my_var", 2, 0);

    lexems=list_add_first( blank_lexem,lexems);
    lexems=list_add_first( comment_lexem,lexems);
    lexems=list_add_first( valid_lexem,lexems);

   
    lexem_t result = lexem_peek(&lexems); 
    test_assert(result != NULL, "lexem_peek retourne un lexème valide");
    test_assert(strcmp(lexem_get_type(result), "IDENTIFIER") == 0, "lexem_peek trouve le premier lexème non-blank et non-comment");
    test_assert(strcmp(lexem_get_value(result), "my_var") == 0, "lexem_peek retourne le lexème avec la bonne valeur");

    
    lexem_delete(blank_lexem);
    lexem_delete(comment_lexem);
    lexem_delete(valid_lexem);
    list_delete(lexems,lexem_delete);

}





int main(int argc, char *argv[]) {
  unit_test(argc, argv);
  core_test_lexem();
  exit(EXIT_SUCCESS);
}
