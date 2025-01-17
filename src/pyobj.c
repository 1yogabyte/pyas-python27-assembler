#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <errno.h>
#include <pyas/all.h>


pyobj_t pyobj_new(pyobj_type type) {
    // Allouer la mémoire pour l'objet pyobj_t
    pyobj_t obj = (pyobj_t)malloc(sizeof(struct pyobj));
    if (obj == NULL) {
        fprintf(stderr, "Erreur : allocation mémoire échouée pour pyobj_t.\n");
        return NULL;
    }

    obj->type = type;
    obj->refcount = 1; 

    switch (type) {
        
        case PYOBJ_LIST:
            obj->py.list.value = NULL;
            obj->py.list.size = 0;
            break;

        case PYOBJ_STRING:
            obj->py.string.buffer = NULL;
            obj->py.string.length = 0;
            break;

        case PYOBJ_CODEBLOCK:
            obj->py.codeblock = (py_codeblock *)malloc(sizeof(py_codeblock));
            assert(obj->py.codeblock);
            break;

        case PYOBJ_NUMBER:
            obj->py.number.integer = 0;
            break;

        default:
            obj->type = PYOBJ_UNKNOWN; 
            break;
    }

    return obj;
}

int pyobj_get_type (pyobj_t obj)
{
    return obj->type;
}  

void pyobj_delete(pyobj_t obj) {
    if (!obj) {
        return; // Si l'objet est NULL, ne rien faire
    }

    // Si l'objet est une liste, libérer ses valeurs
    if (obj->type == PYOBJ_LIST) {
        if (obj->py.list.value) {
            for (int i = 0; i < obj->py.list.size; i++) {
                pyobj_delete(obj->py.list.value[i]); // Supprimer chaque élément de la liste
            }
            free(obj->py.list.value); // Libérer la mémoire de la liste elle-même
        }
    }

    // Si l'objet est une chaîne de caractères, libérer le buffer
    else if (obj->type == PYOBJ_STRING) {
        if (obj->py.string.buffer) {
            free(obj->py.string.buffer); // Libérer la chaîne de caractères
        }
    }

    // Si l'objet est un codeblock, libérer ses membres internes
    else if (obj->type == PYOBJ_CODEBLOCK) {
        py_codeblock *codeblock = obj->py.codeblock;

        if (codeblock) {
            // Libérer les pointeurs dans le contenu du codeblock
            pyobj_delete(codeblock->binary.content.interned);
            pyobj_delete(codeblock->binary.content.bytecode);
            pyobj_delete(codeblock->binary.content.consts);
            pyobj_delete(codeblock->binary.content.names);
            pyobj_delete(codeblock->binary.content.varnames);
            pyobj_delete(codeblock->binary.content.freevars);
            pyobj_delete(codeblock->binary.content.cellvars);

            // Libérer les pointeurs dans le trailer du codeblock
            pyobj_delete(codeblock->binary.trailer.filename);
            pyobj_delete(codeblock->binary.trailer.name);
            pyobj_delete(codeblock->binary.trailer.lnotab);

            free(codeblock); // Libérer la mémoire du codeblock lui-même
        }
    }

    // Libérer la structure pyobj elle-même
    free(obj);
}

/* LES FONCTIONS NE SONT PAS VRAIMENT MARCHÉ !!!
// analyser les lexemes et retourner un objet Python de type code
pyobj_t parse(list_t *lexems){
    if(list_is_empty(*lexems)){
        fprintf(stderr, "Erreur : liste de lexèmes vide\n");
        return NULL;
    }

    // creer un objet python de type codeblock
    pyobj_t code_obj = pyobj_new(PYOBJ_CODEBLOCK);
    if(!code_obj){
        fprintf(stderr, "Erreur : allocation mémoire pour PYOBJ_CODEBLOCK échouée\n");
        return NULL;
    }

    //analyser le prologue
    if(parse_prologue(lexems) != 0){
        print_parse_error("Prologue invalide", lexems);
        pyobj_delete(code_obj);
        return NULL;
    }

    list_t text_section = list_new();

    //parcourir des lexemes
    while(!list_is_empty(*lexems)){
        lexem_t current_lexem = lexem_peek(lexems);

        //verifier si on atteint une nouvelle section 
        if(lexem_value_strict(current_lexem, ".data") || lexem_value_strict(current_lexem, ".bss")){
            break;
        }

        //ajouter le lexmes courant à la section text
        text_section = list_add_first(current_lexem, text_section);
        *lexems = list_del_first(*lexems, NULL); //avancer dans liste
    }

    //sauvegarder les lexèmes de la section .text dans l'objet codeblock
    code_obj->py.codeblock->binary.content.bytecode = pyobj_new(PYOBJ_LIST);
    if(!code_obj->py.codeblock->binary.content.bytecode){
        fprintf(stderr, "Erreur : Allocation mémoire pour la section bytecode échouée\n");
        pyobj_delete(code_obj);
        list_delete(text_section, NULL);
        return NULL;
    }

    // Créer un tableau dynamique pour les lexèmes
    size_t text_size = list_length(text_section);
    pyobj_t *py_text_array = calloc(text_size, sizeof(pyobj_t));
    if (!py_text_array) {
        fprintf(stderr, "Erreur : Échec de l'allocation mémoire pour py_text_array\n");
        pyobj_delete(code_obj);
        list_delete(text_section, NULL);
        return NULL;
    }

    // Copier les lexèmes dans le tableau
    size_t index = 0;
    while (!list_is_empty(text_section)) {
        lexem_t lex = list_first(text_section);

        // Allouer de l'espace pour py_text_array
        py_text_array[index] = pyobj_new(PYOBJ_STRING);
        if (!py_text_array[index]) {
            fprintf(stderr, "Erreur : allocation mémoire pour PYOBJ_STRING échouée\n");
            return NULL;
        }

        // Copier la valeur du lexème dans le buffer de l'objet string
        py_text_array[index]->py.string.buffer = strdup(lexem_get_value(lex));
        if (!py_text_array[index]->py.string.buffer) {
            fprintf(stderr, "Erreur : allocation mémoire pour la chaîne échouée\n");
            return NULL;
        }

        //Calculer et stocker la longueur de la chaîne
        py_text_array[index]->py.string.length = strlen(py_text_array[index]->py.string.buffer);

    }

    //copie des lexems dans l'objet bytecode
    code_obj->py.codeblock->binary.content.bytecode->py.list.value = py_text_array;
    code_obj->py.codeblock->binary.content.bytecode->py.list.size = list_length(text_section);

    return code_obj;
}

int pyobj_print(pyobj_t pyobj) {
    if (!pyobj) {
        fprintf(stderr, "Erreur : pyobj NULL\n");
        return -1;
    }

    switch (pyobj->type) {
        case PYOBJ_LIST: {
            printf("PYOBJ_LIST (taille=%d):\n", pyobj->py.list.size);
            for (int i = 0; i < pyobj->py.list.size; i++) {
                if (pyobj->py.list.value[i]) {
                    printf("  [%d] ", i);
                    pyobj_print(pyobj->py.list.value[i]);
                } else {
                    printf("  [%d] NULL\n", i);
                }
            }
            break;
        }

        case PYOBJ_STRING: {
            printf("PYOBJ_STRING (taille=%d): \"%s\"\n",
                   pyobj->py.string.length,
                   pyobj->py.string.buffer ? pyobj->py.string.buffer : "(NULL)");
            break;
        }

        case PYOBJ_CODEBLOCK: {
            printf("PYOBJ_CODEBLOCK:\n");
            printf("  Version : %d\n", pyobj->py.codeblock->version_pyvm);
            printf("  Header:\n");
            printf("    Arg count  : %u\n", pyobj->py.codeblock->header.arg_count);
            printf("    Local count: %u\n", pyobj->py.codeblock->header.local_count);
            printf("    Stack size : %u\n", pyobj->py.codeblock->header.stack_size);
            printf("    Flags      : %u\n", pyobj->py.codeblock->header.flags);

            printf("  Binary Content:\n");
            if (pyobj->py.codeblock->binary.content.bytecode) {
                printf("    Bytecode:\n");
                pyobj_print(pyobj->py.codeblock->binary.content.bytecode);
            } else {
                printf("    Bytecode: (NULL)\n");
            }

            if (pyobj->py.codeblock->binary.content.consts) {
                printf("    Consts:\n");
                pyobj_print(pyobj->py.codeblock->binary.content.consts);
            } else {
                printf("    Consts: (NULL)\n");
            }

            // Vous pouvez ajouter d'autres champs du codeblock si nécessaire.
            break;
        }

        case PYOBJ_NUMBER: {
            printf("PYOBJ_NUMBER:\n");
            printf("  ");
            if (pyobj->py.number.integer64) {
                printf("Entier 64-bit : %ld\n", pyobj->py.number.integer64);
            } else if (pyobj->py.number.real) {
                printf("Réel : %f\n", pyobj->py.number.real);
            } else {
                printf("Entier : %d\n", pyobj->py.number.integer);
            }
            break;
        }

        default: {
            printf("PYOBJ_UNKNOWN\n");
            break;
        }
    }

    return 0;
} */





// Vous devrez écrire la fonction pyobj_t parse( list_t *lexems ); qui retournera un objet Python de type code, ou NULL en cas d’erreur de syntaxe, qui
// sera affichée et localisée. Cette fonction implantera l’analyse syntaxique du
// langage assembleur Python à partir de la liste des lexèmes du code source
// obtenue au premier livrable.
// L’objet de code Python retourné ne contiendra pas encore le bytecode ni
// lnotab. À la place, vous stockerez la liste des lexèmes correspondant à la
// section .text du code assembleur Python.