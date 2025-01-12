#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


#include <pyas/lexem.h>
#include <unitest/unitest.h>

void core_test_lexem() {
    test_suite("Test lexem_new");

    lexem_t lex  = NULL;

    // test_abort(lexem_print(lex), "Printing a NULL lexem abort");

    lex = lexem_new("IDENTIFIER", "my_var", 1, 0);
    
    test_assert(lex != NULL, "lexem_new creates a valid lexem");

    lexem_delete(lex);  

}





int main(int argc, char *argv[]) {
  unit_test(argc, argv);
  core_test_lexem();
  exit(EXIT_SUCCESS);
}
