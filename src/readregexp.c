#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <errno.h>

#include <pyas/readdef.h>
#include <pyas/list.h>


struct regexp {
  char type[30];      // Type de l'expression régulière .
  char content[30];   // Contenu de l'expression régulière.
};
//la création de regexp

regexp_t regexp_create(const char *type, const char *content) {
    regexp_t r = malloc(sizeof(struct regexp));
    if (r == NULL) {
        fprintf(stderr, "Erreur : Échec de l'allocation mémoire.\n");
        return NULL;
    }

    // Allocation dynamique pour les champs `type` et `content`
    r->type = malloc(strlen(type) + 1);
    r->content = malloc(strlen(content) + 1);

    if (r->type == NULL || r->content == NULL) {
        fprintf(stderr, "Erreur : Échec de l'allocation mémoire pour les champs.\n");
        free(r->type);
        free(r->content);
        free(r);
        return NULL;
    }

    // Copie des chaînes dans les champs de la structure
    strcpy(r->type, type);
    strcpy(r->content, content);

    return r;
}
void print_regexp(regexp_t e) {
  if( NULL == e) {
      printf("REGEXP non valid");
      return;
  }
  printf("the regexp is : \n");
  printf("  Type %s\n", e->type);
  printf("  Definition : %s\n", e->content);
}