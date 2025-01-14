#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <errno.h>
#include <pyas/all.h>


// fonction pour liberer une expression régulière
int regexp_delete(void *ptr){
  regexp_t *r = (regexp_t *)ptr;
  if(r){
    list_delete(r->content, chargroup_delete_cb);
    free(r);
    return 0; //succès
  }
  return 1; //echec c'est pas obligatoire je pense
}

// Fonction pour creer une expression reguliere
regexp_t* regexp_create(char *type, char *content) {

  regexp_t* r = malloc(sizeof(regexp_t));
  if( NULL == r) {
    printf("Plus de place !\n");
    return NULL;
  }

  strncpy(r->type, type, sizeof(r->type) - 1); 
  r->type[sizeof(r->type) - 1] = '\0'; 
  r->content = re_read(content, 0);
  return r;
}

// Fonction pour afficher une expression reguliere
void regexp_print(regexp_t* r){

  if( NULL == r) {
      printf("Expression invalide\n");
      return ;
    }

    printf("L'expression reguliere est : \n");
    printf("Type : %s\n", r->type);
    printf("Content : ");
    list_print(r->content, chargroup_print_cb);


}

// Fonction pour afficher une expression reguliere
int regexp_print_callback(  void *ptr ) {
  regexp_print( (regexp_t*)ptr );
  return 0;
}


// Fonction pour parser une ligne
regexp_t* regexp_parse(char *line) {
    char type[1024], content[1024];
    char *ptr = line;

    // Skip blank lines or comments
    if (line[0] == '#' || line[0] == '\0' || line[0] == '\n') {
        return NULL;
    }
    
    int i = 0;
    // Parse the type
    while (*ptr != '\t' && *ptr != ' ' ) {
        type[i] = *ptr;
        ptr++;
        i++;
    }
    type[i] = '\0';

    while (*ptr == '\t' || *ptr == ' ')
    {
        ptr++;
    }
    
    // Parse the content
    i = 0;
    while(*ptr != '\0' && *ptr != '\n') {
        content[i] = *ptr;
        ptr++;
        i++;
    }
    content[i] = '\0';

    return regexp_create(type, content);
}


// Fonction pour charger les expressions regulieres
list_t regexp_load( char *filename ) {
  FILE       *fp = NULL;
  char      line[ 1 + STRLEN ];
  queue_t l = NULL;
  

  printf( "Chargement du fichier %s\n", filename );

  fp = fopen( filename, "rt" );
  if ( NULL == fp ) {
    fprintf( stderr, "Impossible de lire %s: %s.\n", filename, strerror( errno ) );
    return NULL;
  }

  while( NULL != fgets( line, STRLEN, fp ) ) {
    regexp_t* r;

    line[ strlen( line ) - 1 ] = '\0';

    r = regexp_parse( line );

    if ( NULL == r ) {
      continue;
    }

    l = enqueue( l, r );
    
  }

  fclose( fp );

  if (queue_empty(l)) {
    fprintf(stderr, "Erreur : aucune expression régulière chargée.\n");
    list_delete(queue_to_list(l), regexp_delete);
    return NULL;
  }

  return queue_to_list(l);
}



// Fonction pour lire le source file 
char* read_source_file(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    fprintf(stderr, "Impossible de lire %s: %s.\n", filename, strerror(errno));
    return NULL;
  }

  fseek(fp, 0, SEEK_END);
  long file_size = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  char *buffer = malloc(file_size + 1);
  if (buffer == NULL) {
    fprintf(stderr, "Plus de place !\n");
    fclose(fp);
    return NULL;
  }

  size_t read_size = fread(buffer, 1, file_size, fp);
  if (read_size != (long unsigned int)file_size) {
    fprintf(stderr, "Erreur de lecture du fichier %s.\n", filename);
    free(buffer);
    fclose(fp);
    return NULL;
  }

  buffer[file_size] = '\0';
  fclose(fp);

  return buffer;
}

/*

Fonction qui permettra de lire les définitions des types de lexèmes dans le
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

*/

list_t lex( char *lex_defs_file, char *source ) {
  queue_t lexemes = queue_new();
  list_t definitions = regexp_load(lex_defs_file);
  char *ptr = read_source_file(source);
  if (ptr == NULL) {
    fprintf(stderr, "Error: Unable to read source file\n");
    return lexemes;
  }

  int line = 1, column = 0;
  char *start = ptr;

  while (*ptr != '\0') {
    regexp_t *matched_regexp = NULL;
    char *end = NULL;
    int error = 0;

    list_t def = definitions;
    while (!list_is_empty(def)) {
      regexp_t *regexp = (regexp_t *)list_first(def);
      if (re_match(regexp->content, ptr, &end, strlen(ptr), &error)) {
        matched_regexp = regexp;
        break;
      }
      def = list_next(def);
    }

    if (matched_regexp) {
      int len = end - ptr;
      char *value = strndup(ptr, len);
      if (value == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        free(start);
        list_delete(queue_to_list(lexemes), lexem_delete );
        list_delete(definitions, regexp_delete);
        return NULL;
        break;
      }
      lexem_t lex = lexem_new(matched_regexp->type, value, line, column);
      lexemes = enqueue(lexemes, lex);
      free(value);

      for (char *p = ptr; p < end; p++) {
        if (*p == '\n') {
          line++;
          column = 0;
        } else {
          column++;
        }
      }
      ptr = end;
    } else {
      fprintf(stderr, "Error: Invalid input at line %d, column %d\n", line, column);
      free(start);
      list_delete(definitions, regexp_delete);
      list_delete(queue_to_list(lexemes), lexem_delete );
      return NULL;
      break;
    }
  }

  free(start);
  list_delete(definitions, regexp_delete);
  list_t lexem_list = queue_to_list(lexemes);
  

  return lexem_list;
}