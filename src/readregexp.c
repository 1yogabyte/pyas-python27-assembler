#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <errno.h>

#include <pyas/readregexp.h>
#include <pyas/list.h>
#define STRLEN 1024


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
/****** Fonction qui charge et traite le fichier texte contenant les définitions des expressions régulières *******/
list_t load_and_process_regexp_file(const char *filename) {
    FILE *file = NULL;
    char line[1 + STRLEN];
    list_t list = NULL;

    printf("Chargement du fichier %s\n", filename);

    file = fopen(filename, "rt");
    if (!file) {
        fprintf(stderr, "Erreur lors de la lecture du fichier %s : %s.\n", filename, strerror(errno));
        return NULL;
    }

    while (fgets(line, STRLEN, file)) {
        char type[1024];
        char content[1024];
        char *ptr = line;

        // Extraction du type
        ptr = strchr(ptr, '\t');
        if (ptr) {
            *ptr = '\0'; // Remplacer le tab par la fin de la chaîne
            strcpy(type, line);
            ptr++;
        } else {
            fprintf(stderr, "Impossible de récupérer le type.\n");
            continue;
        }

        // Extraction du contenu
        if (*ptr == '\0') {
            fprintf(stderr, "Impossible de lire la définition.\n");
            continue;
        }
        strcpy(content, ptr);

        // Créer et ajouter l'expression régulière à la liste
        regexp_t regexp = regexp_create(type, content);
        if (!regexp) {
            fprintf(stderr, "Erreur lors de la création de l'expression régulière.\n");
            continue;
        }

        list = list_add_first((void*)regexp, list);
    }

    fclose(file);
    return list;
}
