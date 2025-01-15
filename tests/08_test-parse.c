#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/all.h>


void test_pars(){
    //test parse_interned_strings(list_t *lexems)
    list_t l=list_new();
    list_add_first("{‘dir::interned’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*",l);
    test_assert(parse_interned_strings(&l)==0,"valide pour interned");
    list_delete(l,lexem_delete);



    //test {‘dir::consts’} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*parse_constants(list_t *lexems) {
    list_t l1=list_new();
    list_add_first("{‘dir::consts’} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*",l1);
    test_assert(parse_constants(&l1)==0,"valide pour dir:: concts");
    list_delete(l1,lexem_delete);

    //// {‘integer’} | {‘float’} | {‘string’} | {‘pycst’} | ⟨tuple⟩
    list_t l2=list_new();
    list_add_first("{‘integer’} | {‘float’} | {‘string’} | {‘pycst’} | ⟨tuple⟩",l1);
    test_assert(parse_constant(&l2)==0,"valide pour integer parse constant");
    list_delete(l2,lexem_delete);


    //// {‘brack::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘brack::right’}

    list_t l3=list_new();
    list_add_first("{‘brack::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘brack::right’}",l3);
    test_assert(parse_list(&l3)==0,"valide pour brack parse_list");
    list_delete(l3,lexem_delete);


    //test pour : ⟨pys⟩ : := ⟨eol⟩* ⟨prologue⟩ ⟨code⟩
    list_t l4=list_new();
    list_add_first("⟨pys⟩ : := ⟨eol⟩* ⟨prologue⟩ ⟨code⟩",l4);
    test_assert(parse_list(&l4)==-1,"valide pour parse_pys");
    list_delete(l4,lexem_delete);


    
}








int main(int argc, char *argv[]) {
  unit_test(argc, argv);
  test_pars();
  exit(EXIT_SUCCESS);
}
