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

  test_assert(strcmp(lexem_get_type(lex), tp)==0, "The lexem has the right type");
  test_assert(strcmp(lexem_get_value(lex), val)==0, "The lexem has the right value");


  test_assert(lexem_get_line(lex) == 1, "The lexem has the right line coordinate");
  test_assert(lexem_get_column(lex) == 0, "The lexem has the right column coordinate");
    
  test_oracle_start(stdout);
  lexem_print(lex);
  test_oracle_check("The lexem is printed correctly","[1:0:IDENTIFIER] my_var");
 
  lexem_delete(lex);  

}





int main(int argc, char *argv[]) {
  unit_test(argc, argv);
  core_test_lexem();
  exit(EXIT_SUCCESS);
}
