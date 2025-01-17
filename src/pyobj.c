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
            // Par défaut, on initialise à un entier 32 bits avec la valeur 0
            obj->py.number.integer = 0;
            break;

        default:
            obj->type = PYOBJ_UNKNOWN; // Type inconnu
            break;
    }

    return obj;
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





// Vous devrez écrire la fonction pyobj_t parse( list_t *lexems ); qui retournera un objet Python de type code, ou NULL en cas d’erreur de syntaxe, qui
// sera affichée et localisée. Cette fonction implantera l’analyse syntaxique du
// langage assembleur Python à partir de la liste des lexèmes du code source
// obtenue au premier livrable.
// L’objet de code Python retourné ne contiendra pas encore le bytecode ni
// lnotab. À la place, vous stockerez la liste des lexèmes correspondant à la
// section .text du code assembleur Python.