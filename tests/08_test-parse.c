#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/all.h>
#include <pyas/queue.h>
#include <pyas/lexem.h>

void test_parse_eol(){
  
  list_t lexems=list_new();
  queue_t q=queue_new();
  test_assert(parse_eol(&lexems)==0,"le test pour list vide");

  q = enqueue(q,lexem_new("blank", " ", 1, 0));
  q = enqueue(q,lexem_new("comment", " # comment", 2, 1));
  q = enqueue(q,lexem_new("newline", "\n", 4, 2));
  q = enqueue(q,lexem_new("blank", " ", 1, 0));

  lexems = queue_to_list(q);
  test_assert(parse_eol(&lexems)==0,"le test pour list non vide sans newline");

  list_delete(lexems,lexem_delete);

}


void test_parse_insn(){

  test_suite("parse_insn");
  test_suite("parse_insn::0");
  list_t lexems1=list_new();
  queue_t q1=queue_new();
  q1 = enqueue(q1,lexem_new("insn::0", " ", 4, 2));
  lexems1 = queue_to_list(q1);
  test_assert(parse_insn(&lexems1)==0,"le test pour insn::0 passe");
  list_delete(lexems1,lexem_delete);

  test_suite("parse_insn::1");
  list_t lexems2=list_new();
  queue_t q2=queue_new();
  q2 = enqueue(q2,lexem_new("insn::1", " ", 4, 2));
  q2 = enqueue(q2,lexem_new("integer::dec", " ", 4, 3));
  lexems2 = queue_to_list(q2);
  test_assert(parse_insn(&lexems2)==0,"le test pour insn::1 avec integer passe");
  list_delete(lexems2,lexem_delete);

  list_t lexems3=list_new();
  queue_t q3=queue_new();
  q3 = enqueue(q3,lexem_new("insn::1", " ", 4, 2));
  q3 = enqueue(q3,lexem_new("symbol", " ", 4, 3));
  lexems3 = queue_to_list(q3);
  test_assert(parse_insn(&lexems3)==0,"le test pour insn::1 avec symbol passe");
  list_delete(lexems3,lexem_delete);


}


void test_parse_source_lineno(){
  // {‘dir::line’} {‘blank’} {‘integer::dec’}
  list_t lexems2=list_new();
  queue_t q2=queue_new();

  q2= enqueue(q2,lexem_new("dir::line", " ", 2, 2));
  q2= enqueue(q2,lexem_new("blank", " ", 1, 0));
  q2= enqueue(q2,lexem_new("integer::dec", " ", 1, 1));
  lexems2 = queue_to_list(q2);
  test_assert(parse_source_lineno(&lexems2)==0,"le test pour parse source lineno avec blank passe");
  list_delete(lexems2,lexem_delete);

  list_t lexems3=list_new();
  queue_t q3=queue_new();
  q3= enqueue(q3,lexem_new("dir::line", " ", 2, 2));
  q3= enqueue(q3,lexem_new("integer::dec", " ", 1, 0));
  lexems3 = queue_to_list(q3);
  test_assert(parse_source_lineno(&lexems3)==0,"le test pour parse source lineno sans blank passe");
  list_delete(lexems3,lexem_delete);
 
}


void test_parse_label(){
  // {‘symbol’} {‘blank’} {‘colon’}
  list_t lexems4=list_new();
  queue_t q4 = queue_new();

  q4= enqueue(q4,lexem_new("symbol", " ", 2, 2));
  q4= enqueue(q4,lexem_new("blank", " ", 1, 0));
  q4= enqueue(q4,lexem_new("colon", " ", 1, 1));
  lexems4 = queue_to_list(q4);
  test_assert(parse_label(&lexems4)==0,"le test pour parse label avec blank passe");
  list_delete(lexems4,lexem_delete);

  list_t lexems5=list_new();
  queue_t q5 = queue_new();
  q5= enqueue(q5,lexem_new("symbol", " ", 2, 2));
  q5= enqueue(q5,lexem_new("colon", " ", 1, 0));
  lexems5 = queue_to_list(q5);
  test_assert(parse_label(&lexems5)==0,"le test pour parse label sans blank passe");
  list_delete(lexems5,lexem_delete);
}


// ⟨insn⟩ | ⟨source-lineno⟩ | ⟨label⟩
void test_parse_assembly_line(){
  list_t lexems6 = list_new();
  queue_t q6 = queue_new();
  
  q6 = enqueue(q6,lexem_new("insn::0", " ", 2, 2));
  lexems6 = queue_to_list(q6);
  test_assert(parse_assembly_line(&lexems6)==0,"le test pour parse_assembly - <insn> passe");
  list_delete(lexems6,lexem_delete);

  list_t lexems7 = list_new();
  queue_t q7 = queue_new();
  q7= enqueue(q7,lexem_new("dir::line", " ", 2, 2));
  q7= enqueue(q7,lexem_new("integer::dec", " ", 1, 0));
  lexems7= queue_to_list(q7);
  test_assert(parse_assembly_line(&lexems7)==0,"le test pour parse_assembly - <source-lineno> passe");
  list_delete(lexems7,lexem_delete);

  list_t lexems8= list_new();
  queue_t q8 = queue_new();
  q8 = enqueue(q8,lexem_new("symbol", " ", 2, 2));
  q8 = enqueue(q8,lexem_new("colon", " ", 1, 0));
  lexems8 = queue_to_list(q8);
  test_assert(parse_assembly_line(&lexems8)==0,"le test pour parse_assembly - <label> passe");
  list_delete(lexems8,lexem_delete);

  
} 
// {‘dir::text’} ⟨eol⟩ ( ⟨assembly-line⟩ ⟨eol⟩ )*
void test_parse_code(){
  list_t lexems9 =list_new();
  queue_t q9 = queue_new();
  q9 = enqueue(q9,lexem_new("dir::text", " ", 2, 2));
  q9 = enqueue(q9,lexem_new("newline", " ", 1, 0));
  lexems9 = queue_to_list(q9);
  test_assert(parse_code(&lexems9)==0,"le test pour parse_code sans assembly et eol passe");
  list_delete(lexems9,lexem_delete);

  list_t lexems10 =list_new();
  queue_t q10 = queue_new();
  q10 = enqueue(q10,lexem_new("dir::text", " ", 2, 2));
  q10 = enqueue(q10,lexem_new("newline", " ", 1, 0));
  q10 = enqueue(q10,lexem_new("symbol", " ", 1, 1));
  q10 = enqueue(q10,lexem_new("colon", " ", 1, 1));
  q10 = enqueue(q10,lexem_new("newline", " ", 1, 1));
  lexems10 = queue_to_list(q10);
  test_assert(parse_code(&lexems10)==0,"le test pour parse code avec assembly et eol passe");
  list_delete(lexems10,lexem_delete);


}


// {‘dir::cellvars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
void test_parse_cellvars() {
  list_t lexems11=list_new();
  queue_t q11 = queue_new();
  q11 = enqueue(q11, lexem_new("dir::cellvars", " ", 2, 2));
  q11 = enqueue(q11,lexem_new("newline", " ", 1, 0));
  //q11 = enqueue(q11,lexem_new("string", " ", 1, 1));
  //q11 = enqueue(q11,lexem_new("blank", " ", 1, 1));

  lexems11 = queue_to_list(q11);
  test_assert(parse_cellvars(&lexems11)==0,"le test pour parse code passe");
  list_delete(lexems11,lexem_delete);

}

// {‘dir::freevars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
void test_parse_freevars(){
  list_t lexems8=list_new();
  queue_t q8 = queue_new();
  q8 = enqueue(q8, lexem_new("dir::freevars", " ", 2, 2));
  q8 = enqueue(q8,lexem_new("newline", " ", 1, 0));
  lexems8 = queue_to_list(q8);
  test_assert(parse_freevars(&lexems8)==0,"le test pour parse_freevars sans string et eol passe");
  list_delete(lexems8,lexem_delete);

  list_t lexems9=list_new();
  queue_t q9 = queue_new();
  q9 = enqueue(q9, lexem_new("dir::freevars", " ", 2, 2));
  q9 = enqueue(q9,lexem_new("newline", " ", 1, 0));
  q9 = enqueue(q9,lexem_new("string", " ", 1, 1));
  q9 = enqueue(q9,lexem_new("newline", " ", 1, 1));
  lexems9 = queue_to_list(q9);
  test_assert(parse_freevars(&lexems9)==0,"le test pour parse_freevars avec string et eol passe");
  list_delete(lexems9,lexem_delete);

}

// {‘dir::varnames’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
void test_parse_varnames(){

  list_t lexems10=list_new();
  queue_t q10 = queue_new();
  q10 = enqueue(q10, lexem_new("dir::varnames", " ", 2, 2));
  q10 = enqueue(q10,lexem_new("newline", " ", 1, 0));
  lexems10 = queue_to_list(q10);
  test_assert(parse_varnames(&lexems10)==0,"le test pour parse_varnames sans string et eol passe");
  list_delete(lexems10,lexem_delete);

  list_t lexems11=list_new();
  queue_t q11 = queue_new();
  q11 = enqueue(q11, lexem_new("dir::varnames", " ", 2, 2));
  q11 = enqueue(q11,lexem_new("newline", " ", 1, 0));
  q11 = enqueue(q11,lexem_new("string", " ", 1, 1));
  q11 = enqueue(q11,lexem_new("newline", " ", 1, 1));
  lexems11 = queue_to_list(q11);
  test_assert(parse_varnames(&lexems11)==0,"le test pour parse_varnames avec string et eol passe");
  list_delete(lexems11,lexem_delete);

}

// {‘dir::names’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
void test_parse_names(){

  list_t lexems12=list_new();
  queue_t q12 = queue_new();
  q12 = enqueue(q12, lexem_new("dir::names", " ", 2, 2));
  q12 = enqueue(q12,lexem_new("newline", " ", 1, 0));
  lexems12 = queue_to_list(q12);
  test_assert(parse_names(&lexems12)==0,"le test pour parse_names sans string et eol passe");
  list_delete(lexems12,lexem_delete);

  list_t lexems13=list_new();
  queue_t q13 = queue_new();
  q13 = enqueue(q13, lexem_new("dir::names", " ", 2, 2));
  q13 = enqueue(q13,lexem_new("newline", " ", 1, 0));
  q13 = enqueue(q13,lexem_new("string", " ", 1, 1));
  q13 = enqueue(q13,lexem_new("newline", " ", 1, 1));
  lexems13 = queue_to_list(q13);
  test_assert(parse_names(&lexems13)==0,"le test pour parse_names avec string et eol passe");
  list_delete(lexems13,lexem_delete);
}

// {‘paren::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘paren::right’}
void test_parse_tuple(){
  list_t lexems14=list_new();
  queue_t q14 = queue_new();
  q14 = enqueue(q14, lexem_new("paren::left", " ", 2, 2));
  q14 = enqueue(q14,lexem_new("blank", " ", 1, 0));
  q14 = enqueue(q14,lexem_new("integer", " ", 1, 1));
  q14 = enqueue(q14,lexem_new("paren::right", " ", 1, 1));
  lexems14 = queue_to_list(q14);
  test_assert(parse_tuple(&lexems14)==0,"le test pour parse_tuple avec constant passe");
  list_delete(lexems14,lexem_delete);

  list_t lexems15=list_new();
  queue_t q15 = queue_new();
  q15 = enqueue(q15, lexem_new("paren::left", " ", 2, 2));
  q15 = enqueue(q15,lexem_new("paren::right", " ", 1, 0));
  lexems15 = queue_to_list(q15);
  test_assert(parse_tuple(&lexems15)==0,"le test pour parse_tuple evec seulement parenthese passe");
  list_delete(lexems15,lexem_delete);

}
// {‘brack::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘brack::right’}
void test_parse_list(){

  list_t lexems16=list_new();
  queue_t q16 = queue_new();
  q16 = enqueue(q16, lexem_new("brack::left", " ", 2, 2));
  q16 = enqueue(q16,lexem_new("blank", " ", 1, 0));
  q16 = enqueue(q16,lexem_new("integer", " ", 1, 1));
  q16 = enqueue(q16,lexem_new("brack::right", " ", 1, 1));
  lexems16 = queue_to_list(q16);
  test_assert(parse_list(&lexems16)==0,"le test pour parse_list avec constant passe");
  list_delete(lexems16,lexem_delete);

  list_t lexems17=list_new();
  queue_t q17 = queue_new();
  q17 = enqueue(q17, lexem_new("brack::left", " ", 2, 2));
  q17 = enqueue(q17,lexem_new("brack::right", " ", 1, 0));
  lexems17 = queue_to_list(q17);
  test_assert(parse_list(&lexems17)==0,"le test pour parse_list evec seulement parenthese passe");
  list_delete(lexems17,lexem_delete);

}


//// {‘integer’} | {‘float’} | {‘string’} | {‘pycst’} | ⟨tuple⟩
void test_parse_constant(){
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

// {‘dir::consts’} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*
void test_parse_constants(){

  list_t lexems18=list_new();
  queue_t q18 = queue_new();
  q18 = enqueue(q18, lexem_new("dir::consts", " ", 2, 2));
  q18 = enqueue(q18,lexem_new("newline", " ", 1, 0));
  lexems18 = queue_to_list(q18);
  test_assert(parse_constants(&lexems18)==0,"le test pour parse_constants sans constant et eol passe");
  list_delete(lexems18,lexem_delete);

  list_t lexems19=list_new();
  queue_t q19 = queue_new();
  q19 = enqueue(q19, lexem_new("dir::consts", " ", 2, 2));
  q19 = enqueue(q19,lexem_new("newline", " ", 1, 0));
  q19 = enqueue(q19,lexem_new("integer", " ", 1, 1));
  q19 = enqueue(q19,lexem_new("newline", " ", 1, 1));
  lexems19 = queue_to_list(q19);
  test_assert(parse_constants(&lexems19)==0,"le test pour parse_constants avec constant et eol passe");
  list_delete(lexems19,lexem_delete);

}

void test_internded_strings(){
   queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::interned", "(", 5, 0));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_interned_strings(&l) == 0, "valide pour tuple parse constant");
    list_delete(l,lexem_delete);
    //autre exemple:
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::interned", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("string", "1", 5, 2));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 3));
    l1 = queue_to_list(q1);
    test_assert(parse_interned_strings(&l1) == 0, "valide pour tuple parse constant");
    list_delete(l1,lexem_delete);

    

}
// ⟨set-posonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘posonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
void test_parse_set_posonly_arg_count(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("posonly_arg_count", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_posonly_arg_count(&l) == 0, "valide pour tuple parse constant");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("kwonly_arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_posonly_arg_count(&l1) == -1, "valide pour tuple parse constant");
    list_delete(l1,lexem_delete);
    
}
// ⟨set-kwonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘kwonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
void test_parse_set_kwonly_arg_count(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("kwonly_arg_count", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_kwonly_arg_count(&l) == 0, "valide pour tuple parse constant");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("kwonly_arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_kwonly_arg_count(&l1) == -1, "valide pour tuple parse constant");
    list_delete(l1,lexem_delete);

}
// ⟨set-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
void test_parse_set_arg_count(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("arg_count", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_arg_count(&l) == 0, "valide pour tuple parse constant");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_arg_count(&l1) == -1, "valide pour tuple parse constant");
    list_delete(l1,lexem_delete);

}
// ⟨set-stack-size⟩ : := {‘dir::set’} {‘blank’} {‘stack_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
void test_parse_set_stack_size(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("stack_size", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_stack_size(&l) == 0, "valide pour stack_size");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_stack_size(&l1) == -1, "valide pour stack_size");
    list_delete(l1,lexem_delete);

}

// ⟨set-source-size⟩ : := {‘dir::set’} {‘blank’} {‘source_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
void test_parse_set_source_size(){
   queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("source_size", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_stack_size(&l) == 0, "valide pour stack_size");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_source_size(&l1) == -1, "valide pour stack_size");
    list_delete(l1,lexem_delete);

}

// ⟨set-name⟩ : := {‘dir::set’} {‘blank’} {‘name’} {‘blank’} {‘string’} ⟨eol⟩
void test_parse_set_name(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("name", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("string", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_name(&l) == 0, "valide pour parse set name");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_name(&l1) == -1, "valide pour parse name");
    list_delete(l1,lexem_delete);


}

// ⟨set-filename⟩ : := {‘dir::set’} {‘blank’} {‘filename’} {‘blank’} {‘string’} ⟨eol⟩
void test_parse_set_filename(){
   queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("filename", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("string", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_filename(&l) == 0, "valide pour parse set name");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_filename(&l1) == -1, "valide pour parse name");
    list_delete(l1,lexem_delete);

}
// ⟨set-flags⟩ : := {‘dir::set’} {‘blank’} {‘flags’} {‘blank’} {‘integer::hex’} ⟨eol⟩
void test_parse_set_flags(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("flags", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::hex", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_flags(&l) == 0, "valide pour parse set name");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_flags(&l1) == -1, "valide pour parse name");
    list_delete(l1,lexem_delete);

}


void test_parse_set_version_pyvm(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("version_pyvm", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_version_pyvm(&l) == 0, "valide pour parse set name");
    list_delete(l,lexem_delete);
    //exemple négatif
    queue_t q1 = queue_new();
    list_t l1 =list_new();
    q1 = enqueue(q1, lexem_new("dir::set", "(", 5, 0));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("arg_count", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("blank", "1", 5, 1));
    q1 = enqueue(q1, lexem_new("integer::dec", "1", 5, 1));
    //q1 = enqueue(q1, lexem_new("newline", "1", 5, 1));
    l1 = queue_to_list(q1);
    test_assert(parse_set_version_pyvm(&l1) == -1, "valide pour parse pyvm");
    list_delete(l1,lexem_delete);

}
// ⟨set-directives⟩ : := ⟨set-version-pyvm⟩ ⟨set-flags⟩ ⟨set-filename⟩ ⟨set-name⟩ [⟨set-source-size⟩] ⟨set-stack-size⟩ ⟨set-arg-count⟩ [set-kwonly-arg-count] [set-posonly-arg-count]
void test_parse_set_directives(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("version_pyvm", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("flags", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::hex", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("filename", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("string", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("name", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("string", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("stack_size", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("arg_count", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    l = queue_to_list(q);
    test_assert(parse_set_version_pyvm(&l) == 0, "valide pour parse set name");
    list_delete(l,lexem_delete);
}
// ⟨prologue⟩ : := ⟨set-directives⟩ ⟨interned-strings⟩ ⟨constants⟩ [⟨names⟩] [⟨varnames⟩] [⟨freevars⟩] [⟨cellvars⟩]
void test_parse_prologue(){

 queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("version_pyvm", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("flags", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::hex", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("filename", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("string", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("name", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("string", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("stack_size", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("arg_count", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::interned", "(", 5, 0));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::consts", " ", 2, 2));
    q = enqueue(q,lexem_new("newline", " ", 1, 0));
    l = queue_to_list(q);
    test_assert(parse_prologue(&l)==0,"le test passe pour parse prologue");
    list_delete(l,lexem_delete);

}

// ⟨pys⟩ : := ⟨eol⟩* ⟨prologue⟩ ⟨code⟩
void test_parse_pys(){
  queue_t q = queue_new();
    list_t l =list_new();
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("version_pyvm", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("flags", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::hex", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("filename", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("string", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("name", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("string", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("stack_size", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::set", "(", 5, 0));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("arg_count", "1", 5, 1));
    q = enqueue(q, lexem_new("blank", "1", 5, 1));
    q = enqueue(q, lexem_new("integer::dec", "1", 5, 1));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::interned", "(", 5, 0));
    q = enqueue(q, lexem_new("newline", "1", 5, 1));
    q = enqueue(q, lexem_new("dir::consts", " ", 2, 2));
    q = enqueue(q,lexem_new("newline", " ", 1, 0));
    q = enqueue(q,lexem_new("dir::text", " ", 2, 2));
    q = enqueue(q,lexem_new("newline", " ", 1, 0));
    l = queue_to_list(q);
    test_assert(parse_pys(&l)==0,"le test passe pour parse pys");
    list_delete(l,lexem_delete);


}





//****************************************************************************




int main(int argc, char *argv[]) {

    unit_test(argc, argv);
    test_parse_eol();
    test_parse_insn();
    test_parse_source_lineno();
    test_parse_label();
    test_parse_assembly_line();
    test_parse_code();
    test_parse_cellvars();
     test_parse_freevars();
     test_parse_varnames();
     test_parse_names();
     test_parse_tuple();
     test_parse_list();
     test_parse_constant();
    test_parse_constants();
     //test_internded_strings();
    // test_parse_set_posonly_arg_count();
    // test_parse_set_kwonly_arg_count();
    // test_parse_set_arg_count();
    // test_parse_set_stack_size();
    // test_parse_set_source_size();
    // test_parse_set_name();
    // test_parse_set_filename();
    // test_parse_set_flags();
    // test_parse_set_version_pyvm();
    // test_parse_set_directives();
    // test_parse_prologue();
    // test_parse_pys();
    exit(EXIT_SUCCESS);
}


