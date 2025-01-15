#ifndef _PARSE_H_
#define _PARSE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <pyas/all.h>

// {‘dir::interned’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_interned_strings(list_t *lexems);

// {‘dir::consts’} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*
int parse_constants(list_t *lexems);

// {‘integer’} | {‘float’} | {‘string’} | {‘pycst’} | ⟨tuple⟩
int parse_constant(list_t *lexems);

// {‘brack::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘brack::right’}
int parse_list(list_t *lexems);

// {‘paren::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘paren::right’}
int parse_tuple(list_t *lexems);

// {‘dir::names’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_names(list_t *lexems);

// {‘dir::varnames’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_varnames(list_t *lexems);

// {‘dir::freevars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_freevars(list_t *lexems);

// {‘dir::cellvars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
int parse_cellvars(list_t *lexems);

// {‘dir::text’} ⟨eol⟩ ( ⟨assembly-line⟩ ⟨eol⟩ )*
int parse_code(list_t *lexems);

// ⟨insn⟩ | ⟨source-lineno⟩ | ⟨label⟩
int parse_assembly_line(list_t *lexems);

// {‘symbol’} {‘blank’} {‘colon’}
int parse_label(list_t *lexems);


// {‘dir::line’} {‘blank’} {‘integer::dec’}
int parse_source_lineno(list_t *lexems);

// {‘insn::0’}  | {‘insn::1’} ( {‘integer::dec’} | {‘symbol’} )
int parse_insn(list_t *lexems);

// ([{‘blank’}] [{‘comment’}] {‘newline’} [{’blank’}])*
int parse_eol(list_t *lexems);


#ifdef __cplusplus
}
#endif

#endif /* _PARSE_H_ */
