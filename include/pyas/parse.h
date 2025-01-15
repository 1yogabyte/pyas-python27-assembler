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


/* Fonction parsing de grammaire 10.1 */

// ⟨pys⟩ : := ⟨eol⟩* ⟨prologue⟩ ⟨code⟩
int parse_pys(list_t *lexems);

// ⟨prologue⟩ : := ⟨set-directives⟩ ⟨interned-strings⟩ ⟨constants⟩ [⟨names⟩] [⟨varnames⟩] [⟨freevars⟩] [⟨cellvars⟩]
int parse_prologue(list_t *lexems);

// ⟨set-directives⟩ : := ⟨set-version-pyvm⟩ ⟨set-flags⟩ ⟨set-filename⟩ ⟨set-name⟩ [⟨set-source-size⟩] ⟨set-stack-size⟩ ⟨set-arg-count⟩ [set-kwonly-arg-count] [set-posonly-arg-count]
int parse_set_directives(list_t *lexems);

// ⟨set-version-pyvm⟩ : := {‘dir::set’} {‘blank’} {‘version_pyvm’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_version_pyvm(list_t *lexems);

// ⟨set-flags⟩ : := {‘dir::set’} {‘blank’} {‘flags’} {‘blank’} {‘integer::hex’} ⟨eol⟩
int parse_set_flags(list_t *lexems);

// ⟨set-filename⟩ : := {‘dir::set’} {‘blank’} {‘filename’} {‘blank’} {‘string’} ⟨eol⟩
int parse_set_filename(list_t *lexems);

// ⟨set-name⟩ : := {‘dir::set’} {‘blank’} {‘name’} {‘blank’} {‘string’} ⟨eol⟩
int parse_set_name(list_t *lexems);

// ⟨set-source-size⟩ : := {‘dir::set’} {‘blank’} {‘source_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_source_size(list_t *lexems);

// ⟨set-stack-size⟩ : := {‘dir::set’} {‘blank’} {‘stack_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_stack_size(list_t *lexems);

// ⟨set-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_arg_count(list_t *lexems);

// ⟨set-kwonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘kwonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_kwonly_arg_count(list_t *lexems);

// ⟨set-posonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘posonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_posonly_arg_count(list_t *lexems);


#ifdef __cplusplus
}
#endif

#endif /* _PARSE_H_ */
