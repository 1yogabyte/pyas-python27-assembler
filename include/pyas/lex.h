#ifndef _LEX_H_
#define _LEX_H_

#ifdef __cplusplus
extern "C" {
#endif

#define STRLEN 1023

#include <pyas/all.h>

// Structure de l'expression régulière 
typedef struct {
    char type[STRLEN];
    list_t content; 
} regexp_t;


regexp_t* regexp_create(char *type, char *content);
void regexp_print(regexp_t* r);
int regexp_print_callback(void *ptr);
list_t regexp_load(char *filename); 
regexp_t* regexp_parse(char *line);
char* read_source_file(const char *filename);
list_t lex( char *lex_defs, char *source );

int regexp_delete(void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* _LEX_H_ */
