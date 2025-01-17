#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/pyobj.h>

int main(){
    return 0;
}
/* PASER PAS FINI !!!
    int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage : %s <lex_defs> <source>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *lex_defs_file = argv[1];
    char *source_file = argv[2];

    printf("Analyse lexicale...\n");

    // Charger les définitions lexicales et analyser le fichier source
    list_t lexem_list = lex(lex_defs_file, source_file);

    if (lexem_list == NULL) {
        fprintf(stderr, "Erreur : Aucun lexème n'a pu être généré.\n");
        exit(EXIT_FAILURE);
    }

    printf("Analyse syntaxique...\n");

    // Effectuer l'analyse syntaxique
    pyobj_t code_obj = parse(&lexem_list);

    if (code_obj == NULL) {
        fprintf(stderr, "Erreur : Une erreur syntaxique a été détectée.\n");
        exit(EXIT_FAILURE);
    }

    printf("Objet de code Python généré :\n");

    // Afficher l'objet de code Python généré
    if (pyobj_print(code_obj) < 0) {
        fprintf(stderr, "Erreur : Impossible d'afficher l'objet de code Python.\n");
        pyobj_delete(code_obj);
        exit(EXIT_FAILURE);
    }

    // Libérer la mémoire et quitter avec succès
    pyobj_delete(code_obj);
    list_delete(lexem_list, lexem_delete);
    exit(EXIT_SUCCESS);
} */
