#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/lex.h>


/* //fonction pour afficher les lexèmes
void print_lexemes(list_t lexem_list) {
    if (lexem_list == NULL) {
        printf("Aucun lexème n'a été trouvé.\\n");
        return;
    }

    printf("Liste des lexèmes reconnus :\\n");

    while (!list_is_empty(lexem_list)) {
        lexem_t *lex = (lexem_t *)list_first(lexem_list);
        lexem_print(lex); //Appeler lexem_print pour afficher le lexème
        lexem_list = list_next(lexem_list); //Avancer dans la liste
    }
} */  //la même fonction de list_print

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage : %s <lex_defs> <source>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *lex_defs_file = argv[1];
    char *source_file = argv[2];

    printf("Analyse lexicale...\n");

    //Charger les définitions lexicales et analyser le fichier source
    list_t lexem_list = lex(lex_defs_file, source_file);

    if (lexem_list == NULL) {
        fprintf(stderr, "Erreur : Aucun lexème n'a pu être généré.\n");
        return EXIT_FAILURE;
    }

    //Afficher les lexèmes reconnus
    list_print(lexem_list, lexem_print);

    return EXIT_SUCCESS;
}
