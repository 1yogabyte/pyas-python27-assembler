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


/* Fonction parsing de grammaire 10.1 */

// ⟨pys⟩ : := ⟨eol⟩* ⟨prologue⟩ ⟨code⟩
int parse_pys(list_t *lexems){
    printf("Parsing pys :\n");

    if(parse_eol(lexems) == 0){
        if(parse_prologue(lexems) == 0){
            if(parse_code(lexems) == 0){
                return 0;
            }
        }
    }
    return -1;
}

// ⟨prologue⟩ : := ⟨set-directives⟩ ⟨interned-strings⟩ ⟨constants⟩ [⟨names⟩] [⟨varnames⟩] [⟨freevars⟩] [⟨cellvars⟩]
int parse_prologue(list_t *lexems){
    printf("Parsing prologue :\n");

    if(parse_set_directives(lexems) != 0) return -1;
    if(parse_interned_strings(lexems) != 0) return -1;
    if(parse_constants(lexems) != 0) return -1;
    if(parse_names(lexems) != 0) return -1;
    return 0;
}

// ⟨set-directives⟩ : := ⟨set-version-pyvm⟩ ⟨set-flags⟩ ⟨set-filename⟩ ⟨set-name⟩ [⟨set-source-size⟩] ⟨set-stack-size⟩ ⟨set-arg-count⟩ [set-kwonly-arg-count] [set-posonly-arg-count]
int parse_set_directives(list_t *lexems){
    printf("Parsing set-directives :\n");

    if(parse_set_version_pyvm(lexems) != 0) return -1;
    if(parse_set_flags(lexems) != 0) return -1;
    if(parse_set_filename(lexems) != 0) return -1;
    if(parse_set_name(lexems) != 0) return -1;
    return 0;
}

// ⟨set-version-pyvm⟩ : := {‘dir::set’} {‘blank’} {‘version_pyvm’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_version_pyvm(list_t *lexems){
    printf ( "Parsing set-flags :\n");

    if(next_lexem_is(lexems,"dir::set") == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems) ;
        if(next_lexem_is(lexems,"blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems,"version_pyvm") == 1){
                printf("Expected 'version_pyvm'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems,"blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems,"integer::dec") == 1){
                        printf("Expected 'integer::dec'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return -1;
}

// ⟨set-flags⟩ : := {‘dir::set’} {‘blank’} {‘flags’} {‘blank’} {‘integer::hex’} ⟨eol⟩
int parse_set_flags(list_t *lexems){
    printf ( "Parsing set-flags :\n");

    if(next_lexem_is(lexems,"dir::set") == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems);
        if(next_lexem_is(lexems,"blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems,"flags") == 1){
                printf("Expected 'flags'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems,"blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems,"integer::hex") == 1){
                        printf("Expected 'integer::hex'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return -1;
}

// ⟨set-filename⟩ : := {‘dir::set’} {‘blank’} {‘filename’} {‘blank’} {‘string’} ⟨eol⟩
int parse_set_filename(list_t *lexems){
    printf ("Parsing set-filename :\n");

    if(next_lexem_is(lexems,"dir::set" ) == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems);
        if(next_lexem_is(lexems,"blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems,"filename") == 1){
                printf("Expected 'filename'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems,"blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems,"string") == 1){
                        printf("Expected 'string'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return -1;
}

// ⟨set-name⟩ : := {‘dir::set’} {‘blank’} {‘name’} {‘blank’} {‘string’} ⟨eol⟩
int parse_set_name(list_t *lexems){
    printf ( "Parsing set-name :\n" );

    if(next_lexem_is(lexems,"dir::set") == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems);
        if(next_lexem_is(lexems,"blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems,"name") == 1){
                printf("Expected 'name'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems,"blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems,"string") == 1){
                        printf("Expected 'string'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return -1;
}

// ⟨set-source-size⟩ : := {‘dir::set’} {‘blank’} {‘source_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_source_size(list_t *lexems){
    printf ("Parsing set-source-count :\n");

    if(next_lexem_is(lexems,"dir::set") == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems) ;
        if(next_lexem_is(lexems,"blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems,"source_size") == 1){
                printf("Expected 'source_size'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems,"blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems,"integer::dec") == 1){
                        printf("Expected 'integer::dec'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return -1;
}

// ⟨set-stack-size⟩ : := {‘dir::set’} {‘blank’} {‘stack_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_stack_size(list_t *lexems){
    printf ("Parsing set-stack-size :\n");

    if(next_lexem_is(lexems,"dir::set") == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems);
        if(next_lexem_is(lexems,"blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems, "stack_size") == 1){
                printf("Expected 'stack_size'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems,"blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems,"integer::dec") == 1){
                        printf("Expected 'integer::dec'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                        return 0;
                        }
                    }
                }
            }
        }
    }
    return -1;
}

// ⟨set-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_arg_count(list_t *lexems){
    printf ("Parsing set-arg-count :\n");

    if(next_lexem_is(lexems,"dir::set") == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems);
        if(next_lexem_is(lexems,"blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems,"arg_count") == 1){
                printf("Expected 'arg_count'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems,"blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems,"integer::dec") == 1){
                        printf("Expected 'integer::dec'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return -1;
}

// ⟨set-kwonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘kwonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_kwonly_arg_count(list_t *lexems){
    printf ("Parsing set-kwonly-arg-count :\n");

    if(next_lexem_is(lexems,"dir::set") == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems);
        if(next_lexem_is(lexems,"blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems,"kwonly_arg_count") == 1){
                printf("Expected 'posonly_arg_count'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems,"blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems,"integer::dec") == 1){
                        printf("Expected 'integer::dec'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                            return 0;
                        }   
                    }
                }
            }
        }
    }
    return -1;
}

// ⟨set-posonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘posonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_posonly_arg_count(list_t *lexems){
    printf("Parsing set-posonly-arg-count :\n");

    if(next_lexem_is(lexems, "dir::set") == 1){
        printf("Expected 'dir::set'\n");
        lexem_advance(lexems);
        if(next_lexem_is(lexems, "blank") == 1){
            printf("Expected 'blank'\n");
            lexem_advance(lexems);
            if(next_lexem_is(lexems, "prosonly_arg_count") == 1){
                printf("Expected 'prosonly_arg_count'\n");
                lexem_advance(lexems);
                if(next_lexem_is(lexems, "blank") == 1){
                    printf("Expected 'blank'\n");
                    lexem_advance(lexems);
                    if(next_lexem_is(lexems, "integer::dec") == 1){
                        printf("Expected 'integer::dec'\n");
                        lexem_advance(lexems);
                        if(parse_eol(lexems) == 0){
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return -1;
}


