#include <stdio.h>
#include <stdlib.h>
#include <pyas/all.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <lex_defs> <source>\n", argv[0]);
        return EXIT_FAILURE;
    }

    list_t lexem_list = lex(argv[1], argv[2]);
    if (lexem_list == NULL) {
        fprintf(stderr, "Lexical analysis failed: no lexemes generated.\n");
        return EXIT_FAILURE;
    }

    if (parse_pys(&lexem_list) != 0) {
        fprintf(stderr, "Syntax analysis failed.\n");
        list_delete(lexem_list, lexem_delete);
        return EXIT_FAILURE;
    }

    list_delete(lexem_list, lexem_delete);
    return EXIT_SUCCESS;
}
