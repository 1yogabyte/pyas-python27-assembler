#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/all.h>

void test_parse_eol(){

}

void test_parse_insn(){

}

void test_parse_source_lineno(){

}

void test_parse_label(){

}

void test_parse_assembly_line(){

}

void test_parse_code(){

}

void test_parse_cellvars(){

}

void test_parse_freevars(){

}

void test_parse_varnames(){

}

void test_parse_names(){

}

void test_parse_tuple(){

}

void test_parse_list(){

}

void test_parse_constant(){

}


void test_parse_constant(){

    //// {‘integer’} | {‘float’} | {‘string’} | {‘pycst’} | ⟨tuple⟩
    queue_t q2 = queue_new();
    list_t l2 = list_new();
    q2 = enqueue(q2, lexem_new("integer", "1", 1, 0));
    l2 = queue_to_list(q2);
    test_assert(parse_constant(&l2) == 0, "valide pour integer parse constant");
    list_delete(l2, lexem_delete);
    
    queue_t q3 = queue_new();
    list_t l3 =list_new();
    q3 = enqueue(q3, lexem_new("float", "1.0", 2, 0));
    l3 = queue_to_list(q3);
    test_assert(parse_constant(&l3) == 0, "valide pour float parse constant");
    list_delete(l3,lexem_delete);

    queue_t q4 = queue_new();
    list_t l4 =list_new();
    q4 = enqueue(q4, lexem_new("string", "hello", 3, 0));
    l4 = queue_to_list(q4);
    test_assert(parse_constant(&l4) == 0, "valide pour string parse constant");
    list_delete(l4,lexem_delete);

    queue_t q5 = queue_new();
    list_t l5 =list_new();
    q5 = enqueue(q5, lexem_new("pycst", "pycst", 4, 0));
    l5 = queue_to_list(q5);
    test_assert(parse_constant(&l5) == 0, "valide pour pycst parse constant");
    list_delete(l5,lexem_delete);

    queue_t q6 = queue_new();
    list_t l6 =list_new();
    q6 = enqueue(q6, lexem_new("paren::left", "(", 5, 0));
    q6 = enqueue(q6, lexem_new("integer", "1", 5, 1));
    q6 = enqueue(q6, lexem_new("paren::right", ")", 5, 3));
    l6 = queue_to_list(q6);
    test_assert(parse_constant(&l6) == 0, "valide pour tuple parse constant");
    list_delete(l6,lexem_delete);
}


void test_internded_strings(){

    // {‘dir::interned’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*

}

void test_parse_set_posonly_arg_count(){

}

void test_parse_set_kwonly_arg_count(){

}

void test_parse_set_arg_count(){

}

void test_parse_set_stack_size(){

}


void test_parse_set_source_size(){

}


void test_parse_set_name(){

}


void test_parse_set_filename(){

}

void test_parse_set_flags(){

}


void test_parse_set_version_pyvm(){

}

void test_parse_set_directives(){

}

void test_parse_prologue(){

}

void test_parse_pys(){

}


// void test_parse_qq()
//   {
//     // //test parse_interned_strings(list_t *lexems)
//     // list_t l=list_new();
//     // list_add_first("{'dir::interned'} ⟨eol⟩ ( {'string'} ⟨eol⟩ )*",l);
//     // test_assert(parse_interned_strings(&l)==0,"valide pour interned");
//     // list_delete(l,lexem_delete);



//     //test {‘dir::consts’} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*parse_constants(list_t *lexems) {
//     // list_t l1=list_new();
//     // list_add_first("{'dir::consts'} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*",l1);
//     // test_assert(parse_constants(&l1)==0,"valide pour dir:: concts");
//     // list_delete(l1,lexem_delete);

//         // //// {‘brack::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘brack::right’}
//     // list_t l3=list_new();
//     // list_add_first("{'brack::left'} ({'blank'} ⟨constant⟩)* [{'blank'}] {'brack::right'}",l3);
//     // test_assert(parse_list(&l3)==0,"valide pour brack parse_list");
//     // list_delete(l3,lexem_delete);
    

//     // //test pour : ⟨pys⟩ : := ⟨eol⟩* ⟨prologue⟩ ⟨code⟩
//     // list_t l4=list_new();
//     // list_add_first("⟨pys⟩ ::= ⟨eol⟩* ⟨prologue⟩ ⟨code⟩",l4);
//     // test_assert(parse_list(&l4)==-1,"valide pour parse_pys");
//     // list_delete(l4,lexem_delete);
// }


int main(int argc, char *argv[]) {

    unit_test(argc, argv);
    test_parse_constant();
    // test_parse_qq();
    exit(EXIT_SUCCESS);
}


