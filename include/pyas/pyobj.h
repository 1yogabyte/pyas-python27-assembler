#ifndef _PYOBJ_H_
#define _PYOBJ_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <pyas/all.h>
#include <stdint.h>

// Définition des types d'objets comme macros
#define PYOBJ_LIST       1
#define PYOBJ_STRING     2
#define PYOBJ_CODEBLOCK  3
#define PYOBJ_NUMBER     4
#define PYOBJ_UNKNOWN    0
typedef unsigned int pyobj_type;


struct pyobj_t;
typedef struct pyobj *pyobj_t;

typedef struct {
    int version_pyvm;
    struct {
        uint32_t arg_count;
        uint32_t local_count;
        uint32_t stack_size;
        uint32_t flags;
    } header;
    pyobj_t parent;
    struct {
        struct {
            uint32_t magic;
            time_t timestamp;
            uint32_t source_size;
        } header;
        struct {
            pyobj_t interned;
            pyobj_t bytecode;
            pyobj_t consts;
            pyobj_t names;
            pyobj_t varnames;
            pyobj_t freevars;
            pyobj_t cellvars;
        } content;
        struct {
            pyobj_t filename;
            pyobj_t name;
            uint32_t firstlineno;
            pyobj_t lnotab;
        } trailer;
    } binary;
} py_codeblock;


struct pyobj {
    pyobj_type type;
    unsigned int refcount;

    union {
        struct {
            pyobj_t *value;
            int32_t size;
        } list;

        struct {
            char *buffer;
            int32_t length;
        } string;

        py_codeblock *codeblock;

        union {
            int32_t integer;
            int64_t integer64;
            double real;
            struct {
                double real;
                double imag;
            } complex;
        } number;
    } py;
};


pyobj_t pyobj_new(pyobj_type type);
int pyobj_get_type (pyobj_t obj);
void pyobj_delete(pyobj_t obj);
// pyobj_t parse(list_t *lexems);
// int pyobj_print(pyobj_t pyobj);

#ifdef __cplusplus
}
#endif

#endif /* _PYOBJ_H_ */
