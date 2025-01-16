#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


#include <pyas/all.h>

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

}

void test_lexem_parse_peek() {

  //test lexem_peek
  test_suite("Test des lexem_peek");
  test_suite("blank ,comment,IDENTIFIER");
  queue_t lexems = queue_new();
  lexem_t blank_lexem = lexem_new("blank", "", 0, 0);
  lexem_t comment_lexem = lexem_new("comment", "# Commentaire", 1, 0);
  lexem_t valid_lexem = lexem_new("IDENTIFIER", "my_var", 2, 0);

  lexems = enqueue(lexems, blank_lexem);
  lexems = enqueue(lexems, comment_lexem);
  lexems = enqueue(lexems, valid_lexem);

  list_t lex_list = queue_to_list(lexems);

  lexem_t result = lexem_peek(&lex_list); 
  test_assert(result != NULL, "lexem_peek retourne un lexème valide");
  test_assert(strcmp(lexem_get_type(result), "IDENTIFIER") == 0, "lexem_peek trouve le premier lexème non-blank et non-comment");
  test_assert(strcmp(lexem_get_value(result), "my_var") == 0, "lexem_peek retourne le lexème avec la bonne valeur");

  list_delete(lex_list, lexem_delete);

  test_suite("Seulement blank");
  queue_t lexems2 = queue_new();
  lexem_t blank_lexem2 = lexem_new("blank", "", 0, 0);
  lexems2 = enqueue(lexems2, blank_lexem2);
  list_t lex_list2 = queue_to_list(lexems2);

  lexem_t result2 = lexem_peek(&lex_list2);
  test_assert(result2 == NULL, "lexem_peek retourne NULL si la liste ne contient que des lexèmes blancs ou des commentaires");
  list_delete(lex_list2, lexem_delete);


  test_suite("one valid lexem");
  queue_t lexems3 = queue_new();
  lexem_t valid_lexem3 = lexem_new("IDENTIFIER", "my_var", 2, 0);
  lexems3 = enqueue(lexems3, valid_lexem3);
  list_t lex_list3 = queue_to_list(lexems3);

  lexem_t result3 = lexem_peek(&lex_list3);
  test_assert(result3 != NULL, "lexem_peek retourne un lexème valide");
  test_assert(strcmp(lexem_get_type(result3), "IDENTIFIER") == 0, "lexem_peek trouve le premier lexème non-blank et non-comment");
  test_assert(strcmp(lexem_get_value(result3), "my_var") == 0, "lexem_peek retourne le lexème avec la bonne valeur");

  list_delete(lex_list3, lexem_delete);


}

void test_lexem_advance(){

  //test lexem_advance
  test_suite("Test des lexem_advance");
  test_suite("blank ,comment,IDENTIFIER");
  queue_t lexems1 = queue_new();
  lexem_t blank_lexem1 = lexem_new("blank", " ", 0, 0);
  lexem_t comment_lexem1 = lexem_new("comment", "# Commentaire", 1, 0);
  lexem_t valid_lexem1 = lexem_new("IDENTIFIER", "my_var", 2, 0);
  lexem_t valid_lexem2 = lexem_new("integer", "123", 3, 0);

  lexems1 = enqueue(lexems1, blank_lexem1);
  lexems1 = enqueue(lexems1, comment_lexem1);
  lexems1 = enqueue(lexems1, valid_lexem1);
  lexems1 = enqueue(lexems1, valid_lexem2);

  list_t lex_list = queue_to_list( lexems1 );
  
  INFO( "Liste: " ); list_print( lex_list, lexem_print ); printf( "\n" );
  lexem_t result1 = lexem_advance(&lex_list); 
  INFO( "Liste: " ); list_print( lex_list, lexem_print ); printf( "\n" );
  INFO( "result1: " ); lexem_print( result1 ); printf( "\n" );  

  test_assert(result1 != NULL, "lexem_advance retourne un lexème valide");
  test_assert(strcmp(lexem_get_type(result1), "IDENTIFIER") == 0, "lexem_advance retourne le premier lexem valide");
  test_assert(strcmp(lexem_get_value(result1), "my_var") == 0, "lexem_advance retourne le lexème avec la bonne valeur");
  
  lexem_delete(result1);
  list_delete(lex_list, lexem_delete);


  test_suite("Seulement blank");
  queue_t q = queue_new();
  lexem_t blank_lexem = lexem_new("blank", "", 0, 0);
  q = enqueue(q, blank_lexem);
  lex_list = queue_to_list(q);
  lexem_advance(&lex_list);
  test_assert(list_is_empty(lex_list), "lexem_advance ignore les lexèmes blancs");
  list_delete(lex_list, lexem_delete);

  test_suite("Liste one valid lexem");
  queue_t q2 = queue_new();
  lexem_t valid_lexem = lexem_new("IDENTIFIER", "my_var", 2, 0);
  q2 = enqueue(q2, valid_lexem);
  lex_list = queue_to_list(q2);
  lexem_t result2 = lexem_advance(&lex_list);
  test_assert(result2 != NULL, "lexem_advance retourne un lexème valide");
  test_assert(strcmp(lexem_get_type(result2), "IDENTIFIER") == 0, "lexem_advance retourne le premier lexem valide");
  test_assert(strcmp(lexem_get_value(result2), "my_var") == 0, "lexem_advance retourne le lexème avec la bonne valeur");
  lexem_delete(result2);
  list_delete(lex_list, lexem_delete);

  
} 

void test_next_lexem_is(){

  //le test pour next_lexem_is
  queue_t lexems = queue_new();
  lexem_t blank_lexem = lexem_new("blank", "", 0, 0);
  lexem_t comment_lexem = lexem_new("comment", "# Commentaire", 1, 0);
  lexem_t valid_lexem = lexem_new("IDENTIFIER", "my_var", 2, 0);
  lexem_t valid_lexem2 = lexem_new("integer", "123", 3, 0);

  lexems = enqueue(lexems, blank_lexem);
  lexems = enqueue(lexems, comment_lexem);
  lexems = enqueue(lexems, valid_lexem);
  lexems = enqueue(lexems, valid_lexem2);
  list_t lex_list = queue_to_list(lexems);



  // should retrun integer as next lexem
  test_assert(next_lexem_is(&lex_list, "IDENTIFIER") == 1, "lexem est de type IDENTIFIER");

  // consume IDENTIFIER
  lexem_t result2 = lexem_advance(&lex_list);

  // should return integer as next lexem
  test_assert(next_lexem_is(&lex_list, "integer") == 1, "lexem est de type integer");

  // consume integer
  lexem_t result1 = lexem_advance(&lex_list);

  // End of list in lex_list so should return -1 for NULL
  test_assert(next_lexem_is(&lex_list, NULL) == -1, "lexem n'est pas de type demandé");

  lexem_delete(result1);
  lexem_delete(result2);
  list_delete(lex_list, lexem_delete);
}

void test_print_parse_error(){

  //le test pour lex_parse_error
  list_t l = NULL;
  char *message1= "vide";
  char *message2= "type invalide";
  queue_t q = queue_new();
  lexem_t blank_lexem = lexem_new("blanc", "", 0, 0);
  q = enqueue(q, blank_lexem);
  list_t lex_list = queue_to_list( q );

  test_oracle_start(stdout);
  print_parse_error(message1 , &l);
  test_oracle_check("la fonction print_parse_error, Erreur de syntaxe : vide (pas de lexème disponible pour localiser l'erreur)","Erreur de syntaxe : vide (pas de lexème disponible pour localiser l'erreur)");
  
  
  test_oracle_start(stdout);
  print_parse_error(message2, &lex_list);
  test_oracle_check("la fonction print_parse_error, Erreur de syntaxe : type invalide à la ligne 0, colonne 0","Erreur de syntaxe : type invalide à la ligne 0, colonne 0");

  list_delete(lex_list, lexem_delete);
}



int main(int argc, char *argv[]) {
  unit_test(argc, argv);
  core_test_lexem();
  test_lexem_parse_peek();
  test_lexem_advance();
  test_next_lexem_is();
  test_print_parse_error();
  exit(EXIT_SUCCESS);
}
