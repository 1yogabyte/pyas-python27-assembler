/**
 * @file lexem.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief Lexems.
 *
 * Lexems.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <errno.h>

#include <pyas/all.h>

struct lexem {
  char *type;
  char *value;
  int   line;    /* Start at line 1   */
  int   column;  /* Start at column 0 */
};

/*
  Constructor and callbacks for lists/queues of lexems:
 */
lexem_t lexem_new( char *type, char *value, int line, int column ) {
  lexem_t lex = calloc( 1, sizeof( *lex ) );

  assert( lex );

  if ( type  && *type  ) lex->type  = strdup( type );
  if ( value && *value ) lex->value = strdup( value );

  lex->line   = line;
  lex->column = column;

  return lex;
}

int     lexem_print( void *_lex ) {
  lexem_t lex = _lex; /* Start by casting to actual type */

  return printf( "[%d:%d:%s] %s",
         lex->line,
         lex->column,
         lex->type,
         lex->value );
}

int     lexem_delete( void *_lex ) {
  lexem_t lex = _lex;

  if ( lex ) {
    free( lex->type );
    free( lex->value );
  }

  free( lex );

  return 0; 
}


char *lexem_get_type(void *_lex) {
  lexem_t lex = _lex; 
  return lex->type;
}

char *lexem_get_value(void *_lex) {
  lexem_t lex = _lex; 
  return lex->value;
}

int lexem_get_line(void *_lex)
{
  lexem_t lex = _lex; 
  return lex->line;
}

int lexem_get_column(void *_lex)
{
  lexem_t lex = _lex; 
  return lex->column;
}

// Return 1 if lex->type matches type exactly; 0 otherwise.
int lexem_type_strict ( lexem_t lex , char * type ) {
  return ! strcmp ( lex ->type , type );
}

// Return 1 if type is a prefix of lex->type; 0 otherwise.
int lexem_type ( lexem_t lex , char * type ) {
  return lex -> type == strstr ( lex ->type , type );
}

int lexem_value_strict ( lexem_t lex , char * value ) {
  return ! strcmp ( lex ->value , value );
}

int lexem_value ( lexem_t lex , char * value) {
  return lex -> value == strstr ( lex ->value , value );
}

/* Helper functions for syntax analysis. */

// Skip blanks and comments.
lexem_t lexem_peek(list_t *lexems) {
  if (lexems == NULL || *lexems == NULL) {
    printf("Error: lexeme list is empty or invalid\n");
    return NULL;
  }

  list_t current = *lexems;
  while (!list_is_empty(current)) {
    lexem_t lex = list_first(current);
    if (strcmp(lexem_get_type(lex), "blank") != 0 && strcmp(lexem_get_type(lex), "comment") != 0) {
      return lex;
    }
    current = list_next(current);
  }

  if (list_is_empty(current)) {
    printf("Error: all lexemes are blanks or comments\n");
  }

  return NULL;
}

// Return the first useful lexeme from the list.
lexem_t lexem_advance(list_t *lexems) {
  if (list_is_empty(*lexems)) return NULL;

  lexem_t lexem = lexem_peek(lexems);
  if (lexem == NULL) { // No more useful lexemes in this list.
    while (!list_is_empty(*lexems)) *lexems = list_del_first(*lexems, lexem_delete);
    return NULL;
  }

  lexem_t tmp = list_first(*lexems);
  while (tmp && (lexem_type(tmp, "comment") || lexem_type(tmp, "blank"))) {
    *lexems = list_del_first(*lexems, lexem_delete);
    tmp = list_first(*lexems);
  }

  if (!tmp) {
    printf("No valid elements left in the list\n");
    return NULL;
  }

  lexem = lexem_new(lexem_get_type(lexem), lexem_get_value(lexem), lexem_get_line(lexem), lexem_get_column(lexem));
  *lexems = list_del_first(*lexems, lexem_delete);


  return lexem;
}

// Check whether the next useful lexeme has the requested type.
int next_lexem_is(list_t *lexems, char *type){
  if(list_is_empty(*lexems)) return -1;

  lexem_t lexem = lexem_peek(lexems);
  if (lexem == NULL) return -1;
  return lexem_type(lexem, type);
}

// Print parse error msg and locate it using the first lexeme in *lexems.
void print_parse_error(char *msg, list_t *lexems){
  if(lexems ==  NULL || *lexems == NULL){
    printf("Syntax error: %s (no lexeme available to locate the error)\n", msg);
    return;
  }

  lexem_t lexem = (*lexems)->content;
  if( lexem == NULL){
    printf("Syntax error: %s (invalid lexeme)", msg);
  }

  printf( "Syntax error: %s at line %d, column %d", msg, lexem->line, lexem->column);
}







/*
Il vous faudra donc écrire une fonction list_t lex( char *lex_defs, char
*source ) qui permettra de lire les définitions des types de lexèmes dans le
fichier lex_defs et de procéder au découpage en lexèmes du code source
contenu dans le fichier source, pour renvoyer la liste de ces lexèmes.
Nous prendrons donc comme règle que la première expression régulière
reconnue est celle qui donnera son type au lexème. Il vous faudra donc veiller
à construire votre fichier de définitions de types de lexèmes en plaçant judi-
cieusement ces définitions dans le bon ordre, c’est-à-dire dans celui qui vous
permet de reconnaître tels types de lexèmes en priorité, ou d’aller chercher par
défaut le plus long (comme le ferait un moteur d’expressions régulières réel).
Lorsqu’aucune expression régulière n’est reconnue à un endroit du code
source (en cas d’erreur donc), il convient de lever une erreur indiquant qu’une
entrée invalide a été trouvée (et il faudra donner les numéros de ligne et de
colonne de l’incident).

Example :

$ cat output / file . src

# This is a comment !
if 12 :
print a
else :
exit 3.14

$ ./ bin / lexer . exe output / lexer . conf output / file . src

[1:0: comment ] # This is a comment ! [1:20: newline ]
[3:0: keyword :: if ] if [3:2: blank ] [3:3: number :: uint ] 12 [3:5: blank ] [3:6: colon ] : [3:7: newline ]
[4:0: blank ] [4:2: identifier ] print [4:7: blank ] [4:8: identifier ] a [4:9: newline ]
[5:0: keyword :: else ] else [5:4: blank ] [5:5: colon ] : [5:6: newline ]
[6:0: blank ] [6:2: identifier ] exit [6:6: blank ] [6:7: number :: float ] 3.14 [6:11: newline ]
*/

