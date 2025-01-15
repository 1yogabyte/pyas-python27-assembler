#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <errno.h>
#include <pyas/all.h>

// {‘dir::interned’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_interned_strings(list_t *lexems) {
    printf("Parsing interned-strings\n");

    if (!next_lexem_is(lexems, "dir::interned")) {
        print_parse_error("Expected 'dir::interned'", lexems);
        return -1;
    }

    lexem_advance(lexems); // Consume 'dir::interned'

    if (!parse_eol(lexems)) {
        print_parse_error("Expected end of line after 'dir::interned'", lexems);
        return -1;
    }

    while (next_lexem_is(lexems, "string")) {
        lexem_advance(lexems); // Consume 'string'

        if (!parse_eol(lexems)) {
            print_parse_error("Expected end of line after 'string'", lexems);
            return -1;
        }
    }

    return 0;
}

// {‘dir::consts’} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*
int parse_constants(list_t *lexems) {
    return 0;
}

// {‘integer’} | {‘float’} | {‘string’} | {‘pycst’} | ⟨tuple⟩
int parse_constant(list_t *lexems) {
    return 0;
}


// {‘brack::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘brack::right’}
int parse_list(list_t *lexems) {
    return 0;
}

// {‘paren::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘paren::right’}
int parse_tuple(list_t *lexems) {
    return 0;
}

// {‘dir::names’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_names(list_t *lexems) {
    return 0;
}

// {‘dir::varnames’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_varnames(list_t *lexems) {
    return 0;
}

// {‘dir::freevars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_freevars(list_t *lexems) {
    return 0;
}

// {‘dir::cellvars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_cellvars(list_t *lexems) {
    return 0;
}

// {‘dir::text’} ⟨eol⟩ ( ⟨assembly-line⟩ ⟨eol⟩ )*
int parse_code(list_t *lexems) {
    return 0;
}

// ⟨insn⟩ | ⟨source-lineno⟩ | ⟨label⟩
int parse_assembly_line(list_t *lexems) {
    return 0;
}

// {‘symbol’} {‘blank’} {‘colon’}
int parse_label(list_t *lexems) {
    return 0;
}

// {‘dir::line’} {‘blank’} {‘integer::dec’}
int parse_source_lineno(list_t *lexems) {
    return 0;
}

// {‘insn::0’}  | {‘insn::1’} ( {‘integer::dec’} | {‘symbol’} )
int parse_insn(list_t *lexems) {
    return 0;
}

// ([{‘blank’}] [{‘comment’}] {‘newline’} [{’blank’}])*
int parse_eol(list_t *lexems) {

    return 0;
}

