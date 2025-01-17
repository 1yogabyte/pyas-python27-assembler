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
  list_t lexems3=list_new();
  queue_t q3 = queue_new();

  q3= enqueue(q3,lexem_new("symbol", " ", 2, 2));
  q3= enqueue(q3,lexem_new("blank", " ", 1, 0));
  q3= enqueue(q3,lexem_new("colon", " ", 1, 1));
  lexems3 = queue_to_list(q3);
  test_assert(parse_label(&lexems3)==0,"le test pour parse label avec blank passe");
  list_delete(lexems3,lexem_delete);

  list_t lexems4=list_new();
  queue_t q4 = queue_new();
  q4= enqueue(q4,lexem_new("symbol", " ", 2, 2));
  q4= enqueue(q4,lexem_new("colon", " ", 1, 0));
  lexems4 = queue_to_list(q4);
  test_assert(parse_label(&lexems4)==0,"le test pour parse label sans blank passe");
  list_delete(lexems4,lexem_delete);
}


// ⟨insn⟩ | ⟨source-lineno⟩ | ⟨label⟩
void test_parse_assembly_line(){
  list_t lexems = list_new();
  queue_t q = queue_new();
  
  q = enqueue(q,lexem_new("insn::0", " ", 2, 2));
  lexems = queue_to_list(q);
  test_assert(parse_assembly_line(&lexems)==0,"le test pour parse_assembly - <insn> passe");
  list_delete(lexems,lexem_delete);

  list_t lexems1 = list_new();
  queue_t q1 = queue_new();
  q1 = enqueue(q1,lexem_new("dir::line", " ", 2, 2));
  q1 = enqueue(q1,lexem_new("integer::dec", " ", 1, 0));
  lexems1 = queue_to_list(q1);
  test_assert(parse_assembly_line(&lexems1)==0,"le test pour parse_assembly - <source-lineno> passe");
  list_delete(lexems1,lexem_delete);

  list_t lexems2 = list_new();
  queue_t q2 = queue_new();
  q2 = enqueue(q2,lexem_new("symbol", " ", 2, 2));
  q2 = enqueue(q2,lexem_new("colon", " ", 1, 0));
  lexems2 = queue_to_list(q2);
  test_assert(parse_assembly_line(&lexems2)==0,"le test pour parse_assembly - <label> passe");
  list_delete(lexems2,lexem_delete);

  
} 
// {‘dir::text’} ⟨eol⟩ ( ⟨assembly-line⟩ ⟨eol⟩ )*
void test_parse_code(){
  list_t lexems5 =list_new();
  queue_t q5 = queue_new();
  q5 = enqueue(q5,lexem_new("dir::text", " ", 2, 2));
  q5 = enqueue(q5,lexem_new("newline", " ", 1, 0));
  lexems5 = queue_to_list(q5);
  test_assert(parse_code(&lexems5)==0,"le test pour parse_code sans assembly et eol passe");
  list_delete(lexems5,lexem_delete);

  list_t lexems6 =list_new();
  queue_t q6 = queue_new();
  q6 = enqueue(q6,lexem_new("dir::text", " ", 2, 2));
  q6 = enqueue(q6,lexem_new("newline", " ", 1, 0));
  q6 = enqueue(q6,lexem_new("symbol", " ", 1, 1));
  q6 = enqueue(q6,lexem_new("colon", " ", 1, 1));
  q6 = enqueue(q6,lexem_new("newline", " ", 1, 1));
  lexems6 = queue_to_list(q6);
  test_assert(parse_code(&lexems6)==0,"le test pour parse code avec assembly et eol passe");
  list_delete(lexems6,lexem_delete);

}


// {‘dir::cellvars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
void test_parse_cellvars() {
  list_t lexems6=list_new();
  queue_t q6 = queue_new();
  q6 = enqueue(q6, lexem_new("dir::cellvars", " ", 2, 2));
  q6 = enqueue(q6,lexem_new("newline", " ", 1, 0));
  lexems6 = queue_to_list(q6);
  test_assert(parse_cellvars(&lexems6)==0,"le test pour parse_cellvars sans string et eol passe");
  list_delete(lexems6,lexem_delete);

  list_t lexems7=list_new();
  queue_t q7 = queue_new();
  q7 = enqueue(q7, lexem_new("dir::cellvars", " ", 2, 2));
  q7 = enqueue(q7,lexem_new("newline", " ", 1, 0));
  q7 = enqueue(q7,lexem_new("string", " ", 1, 1));
  q7 = enqueue(q7,lexem_new("newline", " ", 1, 1));
  lexems7 = queue_to_list(q7);
  test_assert(parse_cellvars(&lexems7)==0,"le test pour parse_cellvars avec string et eol passe");
  list_delete(lexems7,lexem_delete);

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

// {‘dir::interned’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
void test_interned_strings(){
  list_t lexems20=list_new();
  queue_t q20 = queue_new();
  q20 = enqueue(q20, lexem_new("dir::interned", " ", 2, 2));
  q20 = enqueue(q20,lexem_new("newline", " ", 1, 0));
  lexems20 = queue_to_list(q20);
  test_assert(parse_interned_strings(&lexems20)==0,"le test pour parse_interned_strings sans string et eol passe");
  list_delete(lexems20,lexem_delete);

  list_t lexems21=list_new();
  queue_t q21 = queue_new();
  q21 = enqueue(q21, lexem_new("dir::interned", " ", 2, 2));
  q21 = enqueue(q21,lexem_new("newline", " ", 1, 0));
  q21 = enqueue(q21,lexem_new("string", " ", 1, 1));
  q21 = enqueue(q21,lexem_new("newline", " ", 1, 1));
  lexems21 = queue_to_list(q21);
  test_assert(parse_interned_strings(&lexems21)==0,"le test pour parse_interned_strings avec string et eol passe");
  list_delete(lexems21,lexem_delete);


}

void test_parse_set_posonly_arg_count(){
  list_t lexems22=list_new();
  queue_t q22 = queue_new();
  q22 = enqueue(q22, lexem_new("dir::set", " ", 2, 2));
  q22 = enqueue(q22,lexem_new("blank", " ", 1, 0));
  q22 = enqueue(q22,lexem_new("posonly_arg_count", " ", 1, 1));
  q22 = enqueue(q22,lexem_new("blank", " ", 1, 1));
  q22 = enqueue(q22,lexem_new("integer::dec", " ", 1, 1));
  q22 = enqueue(q22,lexem_new("newline", " ", 1, 1));
  lexems22 = queue_to_list(q22);
  test_assert(parse_set_posonly_arg_count(&lexems22)==0,"le test pour parse_set_posonly_arg_count avec blanc passe");
  list_delete(lexems22,lexem_delete);

  list_t lexems23=list_new();
  queue_t q23 = queue_new();
  q23 = enqueue(q23, lexem_new("dir::set", " ", 2, 2));
  q23 = enqueue(q23,lexem_new("posonly_arg_count", " ", 1, 1));
  q23 = enqueue(q23,lexem_new("integer::dec", " ", 1, 1));
  lexems23 = queue_to_list(q23);
  test_assert(parse_set_posonly_arg_count(&lexems23)==0,"le test pour parse_set_posonly_arg_count sans blanc passe");
  list_delete(lexems23,lexem_delete);

  list_t lexems24=list_new();
  queue_t q24 = queue_new();
  q24 = enqueue(q24, lexem_new("dir::set", " ", 2, 2));
  q24 = enqueue(q24,lexem_new("blank", " ", 1, 0));
  q24 = enqueue(q24,lexem_new("integer::dec", " ", 1, 1));
  q24 = enqueue(q24,lexem_new("newline", " ", 1, 1));
  lexems24 = queue_to_list(q24);
  test_assert(parse_set_posonly_arg_count(&lexems24)==-1,"le test pour parse_set_posonly_arg_count echoue");
  list_delete(lexems24,lexem_delete);
}

// ⟨set-kwonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘kwonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
void test_parse_set_kwonly_arg_count(){
  list_t lexems25=list_new();
  queue_t q25 = queue_new();
  q25 = enqueue(q25, lexem_new("dir::set", " ", 2, 2));
  q25 = enqueue(q25,lexem_new("blank", " ", 1, 0));
  q25 = enqueue(q25,lexem_new("kwonly_arg_count", " ", 1, 1));
  q25 = enqueue(q25,lexem_new("blank", " ", 1, 1));
  q25 = enqueue(q25,lexem_new("integer::dec", " ", 1, 1));
  q25 = enqueue(q25,lexem_new("newline", " ", 1, 1));
  lexems25 = queue_to_list(q25);
  test_assert(parse_set_kwonly_arg_count(&lexems25)==0,"le test pour parse_set_kwonly_arg_count avec blanc passe");
  list_delete(lexems25,lexem_delete);

  list_t lexems26=list_new();
  queue_t q26 = queue_new();
  q26 = enqueue(q26, lexem_new("dir::set", " ", 2, 2));
  q26 = enqueue(q26,lexem_new("kwonly_arg_count", " ", 1, 1));
  q26 = enqueue(q26,lexem_new("integer::dec", " ", 1, 1));
  lexems26 = queue_to_list(q26);
  test_assert(parse_set_kwonly_arg_count(&lexems26)==0,"le test pour parse_set_kwonly_arg_count sans blanc passe");
  list_delete(lexems26,lexem_delete);

  list_t lexems27=list_new();
  queue_t q27 = queue_new();
  q27 = enqueue(q27, lexem_new("dir::set", " ", 2, 2));
  q27 = enqueue(q27,lexem_new("blank", " ", 1, 0));
  q27 = enqueue(q27,lexem_new("integer::dec", " ", 1, 1));
  q27 = enqueue(q27,lexem_new("newline", " ", 1, 1));
  lexems27 = queue_to_list(q27);
  test_assert(parse_set_kwonly_arg_count(&lexems27)==-1,"le test pour parse_set_kwonly_arg_count echoue");
  list_delete(lexems27,lexem_delete);

}

void test_parse_set_arg_count(){

  list_t lexems28=list_new();
  queue_t q28 = queue_new();
  q28 = enqueue(q28, lexem_new("dir::set", " ", 2, 2));
  q28 = enqueue(q28,lexem_new("blank", " ", 1, 0));
  q28 = enqueue(q28,lexem_new("arg_count", " ", 1, 1));
  q28 = enqueue(q28,lexem_new("blank", " ", 1, 1));
  q28 = enqueue(q28,lexem_new("integer::dec", " ", 1, 1));
  q28 = enqueue(q28,lexem_new("newline", " ", 1, 1));
  lexems28 = queue_to_list(q28);
  test_assert(parse_set_arg_count(&lexems28)==0,"le test pour parse_set_arg_count avec blanc passe");
  list_delete(lexems28,lexem_delete);

  list_t lexems29=list_new();
  queue_t q29 = queue_new();
  q29 = enqueue(q29, lexem_new("dir::set", " ", 2, 2));
  q29 = enqueue(q29,lexem_new("arg_count", " ", 1, 1));
  q29 = enqueue(q29,lexem_new("integer::dec", " ", 1, 1));
  lexems29 = queue_to_list(q29);
  test_assert(parse_set_arg_count(&lexems29)==0,"le test pour parse_set_arg_count sans blanc passe");
  list_delete(lexems29,lexem_delete);

  list_t lexems30=list_new();
  queue_t q30 = queue_new();
  q30 = enqueue(q30, lexem_new("dir::set", " ", 2, 2));
  q30 = enqueue(q30,lexem_new("blank", " ", 1, 0));
  q30 = enqueue(q30,lexem_new("integer::dec", " ", 1, 1));
  q30 = enqueue(q30,lexem_new("newline", " ", 1, 1));
  lexems30 = queue_to_list(q30);
  test_assert(parse_set_arg_count(&lexems30)==-1,"le test pour parse_set_arg_count echoue");
  list_delete(lexems30,lexem_delete);

}

// ⟨set-stack-size⟩ : := {‘dir::set’} {‘blank’} {‘stack_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
void test_parse_set_stack_size(){
  list_t lexems31=list_new();
  queue_t q31 = queue_new();
  q31 = enqueue(q31, lexem_new("dir::set", " ", 2, 2));
  q31 = enqueue(q31,lexem_new("blank", " ", 1, 0));
  q31 = enqueue(q31,lexem_new("stack_size", " ", 1, 1));
  q31 = enqueue(q31,lexem_new("blank", " ", 1, 1));
  q31 = enqueue(q31,lexem_new("integer::dec", " ", 1, 1));
  q31 = enqueue(q31,lexem_new("newline", " ", 1, 1));
  lexems31 = queue_to_list(q31);
  test_assert(parse_set_stack_size(&lexems31)==0,"le test pour parse_set_stack_size avec blanc passe");
  list_delete(lexems31,lexem_delete);

  list_t lexems32=list_new();
  queue_t q32 = queue_new();
  q32 = enqueue(q32, lexem_new("dir::set", " ", 2, 2));
  q32 = enqueue(q32,lexem_new("stack_size", " ", 1, 1));
  q32 = enqueue(q32,lexem_new("integer::dec", " ", 1, 1));
  lexems32 = queue_to_list(q32);
  test_assert(parse_set_stack_size(&lexems32)==0,"le test pour parse_set_stack_size sans blanc passe");
  list_delete(lexems32,lexem_delete);

  list_t lexems33=list_new();
  queue_t q33 = queue_new();
  q33 = enqueue(q33, lexem_new("dir::set", " ", 2, 2));
  q33 = enqueue(q33,lexem_new("blank", " ", 1, 0));
  q33 = enqueue(q33,lexem_new("integer::dec", " ", 1, 1));
  q33 = enqueue(q33,lexem_new("newline", " ", 1, 1));
  lexems33 = queue_to_list(q33);
  test_assert(parse_set_stack_size(&lexems33)==-1,"le test pour parse_set_stack_size echoue");
  list_delete(lexems33,lexem_delete);
  
}

// ⟨set-source-size⟩ : := {‘dir::set’} {‘blank’} {‘source_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
void test_parse_set_source_size(){
  list_t lexems34=list_new();
  queue_t q34 = queue_new();
  q34 = enqueue(q34, lexem_new("dir::set", " ", 2, 2));
  q34 = enqueue(q34,lexem_new("blank", " ", 1, 0));
  q34 = enqueue(q34,lexem_new("source_size", " ", 1, 1));
  q34 = enqueue(q34,lexem_new("blank", " ", 1, 1));
  q34 = enqueue(q34,lexem_new("integer::dec", " ", 1, 1));
  q34 = enqueue(q34,lexem_new("newline", " ", 1, 1));
  lexems34 = queue_to_list(q34);
  test_assert(parse_set_source_size(&lexems34)==0,"le test pour parse_set_source_size avec blanc passe");
  list_delete(lexems34,lexem_delete);

  list_t lexems35=list_new();
  queue_t q35 = queue_new();
  q35 = enqueue(q35, lexem_new("dir::set", " ", 2, 2));
  q35 = enqueue(q35,lexem_new("source_size", " ", 1, 1));
  q35 = enqueue(q35,lexem_new("integer::dec", " ", 1, 1));
  lexems35 = queue_to_list(q35);
  test_assert(parse_set_source_size(&lexems35)==0,"le test pour parse_set_source_size sans blanc passe");
  list_delete(lexems35,lexem_delete);

  list_t lexems36=list_new();
  queue_t q36 = queue_new();
  q36 = enqueue(q36, lexem_new("dir::set", " ", 2, 2));
  q36 = enqueue(q36,lexem_new("blank", " ", 1, 0));
  q36 = enqueue(q36,lexem_new("integer::dec", " ", 1, 1));
  q36 = enqueue(q36,lexem_new("newline", " ", 1, 1));
  lexems36 = queue_to_list(q36);
  test_assert(parse_set_source_size(&lexems36)==-1,"le test pour parse_set_source_size echoue");
  list_delete(lexems36,lexem_delete);

}

// ⟨set-name⟩ : := {‘dir::set’} {‘blank’} {‘name’} {‘blank’} {‘string’} ⟨eol⟩
void test_parse_set_name(){
  list_t lexems37=list_new();
  queue_t q37 = queue_new();
  q37 = enqueue(q37, lexem_new("dir::set", " ", 2, 2));
  q37 = enqueue(q37,lexem_new("blank", " ", 1, 0));
  q37 = enqueue(q37,lexem_new("name", " ", 1, 1));
  q37 = enqueue(q37,lexem_new("blank", " ", 1, 1));
  q37 = enqueue(q37,lexem_new("string", " ", 1, 1));
  q37 = enqueue(q37,lexem_new("newline", " ", 1, 1));
  lexems37 = queue_to_list(q37);
  test_assert(parse_set_name(&lexems37)==0,"le test pour parse_set_name avec blanc passe");
  list_delete(lexems37,lexem_delete);

  list_t lexems38=list_new();
  queue_t q38 = queue_new();
  q38 = enqueue(q38, lexem_new("dir::set", " ", 2, 2));
  q38 = enqueue(q38,lexem_new("name", " ", 1, 1));
  q38 = enqueue(q38,lexem_new("string", " ", 1, 1));
  lexems38 = queue_to_list(q38);
  test_assert(parse_set_name(&lexems38)==0,"le test pour parse_set_name sans blanc passe");
  list_delete(lexems38,lexem_delete);

  list_t lexems39=list_new();
  queue_t q39 = queue_new();
  q39 = enqueue(q39, lexem_new("dir::set", " ", 2, 2));
  q39 = enqueue(q39,lexem_new("blank", " ", 1, 0));
  q39 = enqueue(q39,lexem_new("string", " ", 1, 1));
  q39 = enqueue(q39,lexem_new("newline", " ", 1, 1));
  lexems39 = queue_to_list(q39);
  test_assert(parse_set_name(&lexems39)==-1,"le test pour parse_set_name echoue");
  list_delete(lexems39,lexem_delete);
}

// ⟨set-filename⟩ : := {‘dir::set’} {‘blank’} {‘filename’} {‘blank’} {‘string’} ⟨eol⟩
void test_parse_set_filename(){
  
  list_t lexems40=list_new();
  queue_t q40 = queue_new();
  q40 = enqueue(q40, lexem_new("dir::set", " ", 2, 2));
  q40 = enqueue(q40,lexem_new("blank", " ", 1, 0));
  q40 = enqueue(q40,lexem_new("filename", " ", 1, 1));
  q40 = enqueue(q40,lexem_new("blank", " ", 1, 1));
  q40 = enqueue(q40,lexem_new("string", " ", 1, 1));
  q40 = enqueue(q40,lexem_new("newline", " ", 1, 1));
  lexems40 = queue_to_list(q40);
  test_assert(parse_set_filename(&lexems40)==0,"le test pour parse_set_filename avec blanc passe");
  list_delete(lexems40,lexem_delete);

  list_t lexems41=list_new();
  queue_t q41 = queue_new();
  q41 = enqueue(q41, lexem_new("dir::set", " ", 2, 2));
  q41 = enqueue(q41,lexem_new("filename", " ", 1, 1));
  q41 = enqueue(q41,lexem_new("string", " ", 1, 1));
  lexems41 = queue_to_list(q41);
  test_assert(parse_set_filename(&lexems41)==0,"le test pour parse_set_filename sans blanc passe");
  list_delete(lexems41,lexem_delete);

  list_t lexems42=list_new();
  queue_t q42 = queue_new();
  q42 = enqueue(q42, lexem_new("dir::set", " ", 2, 2));
  q42 = enqueue(q42,lexem_new("blank", " ", 1, 0));
  q42 = enqueue(q42,lexem_new("string", " ", 1, 1));
  q42 = enqueue(q42,lexem_new("newline", " ", 1, 1));
  lexems42 = queue_to_list(q42);
  test_assert(parse_set_filename(&lexems42)==-1,"le test pour parse_set_filename echoue");
  list_delete(lexems42,lexem_delete);


}

// ⟨set-flags⟩ : := {‘dir::set’} {‘blank’} {‘flags’} {‘blank’} {‘integer::hex’} ⟨eol⟩
void test_parse_set_flags(){

  list_t lexems43=list_new();
  queue_t q43 = queue_new();
  q43 = enqueue(q43, lexem_new("dir::set", " ", 2, 2));
  q43 = enqueue(q43,lexem_new("blank", " ", 1, 0));
  q43 = enqueue(q43,lexem_new("flags", " ", 1, 1));
  q43 = enqueue(q43,lexem_new("blank", " ", 1, 1));
  q43 = enqueue(q43,lexem_new("integer::hex", " ", 1, 1));
  q43 = enqueue(q43,lexem_new("newline", " ", 1, 1));
  lexems43 = queue_to_list(q43);
  test_assert(parse_set_flags(&lexems43)==0,"le test pour parse_set_flags avec blanc passe");
  list_delete(lexems43,lexem_delete);

  list_t lexems44=list_new();
  queue_t q44 = queue_new();
  q44 = enqueue(q44, lexem_new("dir::set", " ", 2, 2));
  q44 = enqueue(q44,lexem_new("flags", " ", 1, 1));
  q44 = enqueue(q44,lexem_new("integer::hex", " ", 1, 1));
  lexems44 = queue_to_list(q44);
  test_assert(parse_set_flags(&lexems44)==0,"le test pour parse_set_flags sans blanc passe");
  list_delete(lexems44,lexem_delete);

  list_t lexems45=list_new();
  queue_t q45 = queue_new();
  q45 = enqueue(q45, lexem_new("dir::set", " ", 2, 2));
  q45 = enqueue(q45,lexem_new("blank", " ", 1, 0));
  q45 = enqueue(q45,lexem_new("integer::hex", " ", 1, 1));
  q45 = enqueue(q45,lexem_new("newline", " ", 1, 1));
  lexems45 = queue_to_list(q45);
  test_assert(parse_set_flags(&lexems45)==-1,"le test pour parse_set_flags echoue");
  list_delete(lexems45,lexem_delete);
}


void test_parse_set_version_pyvm(){
  
  list_t lexems46=list_new();
  queue_t q46 = queue_new();
  q46 = enqueue(q46, lexem_new("dir::set", " ", 2, 2));
  q46 = enqueue(q46,lexem_new("blank", " ", 1, 0));
  q46 = enqueue(q46,lexem_new("version_pyvm", " ", 1, 1));
  q46 = enqueue(q46,lexem_new("blank", " ", 1, 1));
  q46 = enqueue(q46,lexem_new("integer::dec", " ", 1, 1));
  q46 = enqueue(q46,lexem_new("newline", " ", 1, 1));
  lexems46 = queue_to_list(q46);
  test_assert(parse_set_version_pyvm(&lexems46)==0,"le test pour parse_set_version_pyvm avec blanc passe");
  list_delete(lexems46,lexem_delete);

  list_t lexems47=list_new();
  queue_t q47 = queue_new();
  q47 = enqueue(q47, lexem_new("dir::set", " ", 2, 2));
  q47 = enqueue(q47,lexem_new("version_pyvm", " ", 1, 1));
  q47 = enqueue(q47,lexem_new("integer::dec", " ", 1, 1));
  lexems47 = queue_to_list(q47);
  test_assert(parse_set_version_pyvm(&lexems47)==0,"le test pour parse_set_version_pyvm sans blanc passe");
  list_delete(lexems47,lexem_delete);

  list_t lexems48=list_new();
  queue_t q48 = queue_new();
  q48 = enqueue(q48, lexem_new("dir::set", " ", 2, 2));
  q48 = enqueue(q48,lexem_new("blank", " ", 1, 0));
  q48 = enqueue(q48,lexem_new("integer::dec", " ", 1, 1));
  q48 = enqueue(q48,lexem_new("newline", " ", 1, 1));
  lexems48 = queue_to_list(q48);
  test_assert(parse_set_version_pyvm(&lexems48)==-1,"le test pour parse_set_version_pyvm echoue");
  list_delete(lexems48,lexem_delete);

}

// ⟨set-directives⟩ : := ⟨set-version-pyvm⟩ ⟨set-flags⟩ ⟨set-filename⟩ ⟨set-name⟩ [⟨set-source-size⟩] ⟨set-stack-size⟩ ⟨set-arg-count⟩ [set-kwonly-arg-count] [set-posonly-arg-count]
void test_parse_set_directives(){

  // Including optionals
  list_t lexems49=list_new();
  queue_t q49 = queue_new();
  q49 = enqueue(q49, lexem_new("dir::set", " ", 1, 0));
  q49 = enqueue(q49,lexem_new("version_pyvm", " ", 2, 0));
  q49 = enqueue(q49,lexem_new("integer::dec", " ", 3, 0));
  q49 = enqueue(q49,lexem_new("newline", " ", 4, 0));


  q49 = enqueue(q49,lexem_new("dir::set", " ", 5,0));
  q49 = enqueue(q49,lexem_new("flags", " ", 6, 0));
  q49 = enqueue(q49,lexem_new("integer::hex", " ", 7, 1));
  q49 = enqueue(q49,lexem_new("newline", " ", 8, 1));


  q49 = enqueue(q49,lexem_new("dir::set", " ", 9, 2));
  q49 = enqueue(q49,lexem_new("filename", " ", 10, 1));
  q49 = enqueue(q49,lexem_new("string", " ", 11, 1));
  q49 = enqueue(q49,lexem_new("newline", " ", 12, 1));

  q49 = enqueue(q49,lexem_new("dir::set", " ", 13, 2));
  q49 = enqueue(q49,lexem_new("name", " ", 14, 1));
  q49 = enqueue(q49,lexem_new("string", " ", 15, 1));
  q49 = enqueue(q49,lexem_new("newline", " ", 16, 1));

  q49 = enqueue(q49,lexem_new("dir::set", " ", 17, 2));
  q49 = enqueue(q49,lexem_new("source_size", " ", 18, 1));
  q49 = enqueue(q49,lexem_new("integer::dec", " ", 19, 1));
  q49 = enqueue(q49,lexem_new("newline", " ", 20, 1));

  q49 = enqueue(q49,lexem_new("dir::set", " ", 21, 2));
  q49 = enqueue(q49,lexem_new("stack_size", " ", 22, 1));
  q49 = enqueue(q49,lexem_new("integer::dec", " ", 23, 1));
  q49 = enqueue(q49,lexem_new("newline", " ", 24, 1));

  q49 = enqueue(q49,lexem_new("dir::set", " ", 25, 2));
  q49 = enqueue(q49,lexem_new("arg_count", " ", 26, 1));
  q49 = enqueue(q49,lexem_new("integer::dec", " ", 27, 1));
  q49 = enqueue(q49,lexem_new("newline", " ", 28, 1));

  q49 = enqueue(q49,lexem_new("dir::set", " ", 29, 2));
  q49 = enqueue(q49,lexem_new("kwonly_arg_count", " ", 30, 1));
  q49 = enqueue(q49,lexem_new("integer::dec", " ", 31, 1));
  q49 = enqueue(q49,lexem_new("newline", " ", 32, 1));

  q49 = enqueue(q49,lexem_new("dir::set", " ", 33, 2));
  q49 = enqueue(q49,lexem_new("posonly_arg_count", " ", 34, 1));
  q49 = enqueue(q49,lexem_new("integer::dec", " ", 35, 1));
  q49 = enqueue(q49,lexem_new("newline", " ", 36, 1));

  lexems49 = queue_to_list(q49);
  test_assert(parse_set_directives(&lexems49)==0,"le test pour parse_set_directives avec tout les directives passe");
  list_delete(lexems49,lexem_delete);

  //Not including optinals
  list_t lexems50=list_new();
  queue_t q50 = queue_new();
  q50 = enqueue(q50, lexem_new("dir::set", " ", 1, 0));
  q50 = enqueue(q50,lexem_new("version_pyvm", " ", 2, 0));
  q50 = enqueue(q50,lexem_new("integer::dec", " ", 3, 0));
  q50 = enqueue(q50,lexem_new("newline", " ", 4, 0));

  q50 = enqueue(q50,lexem_new("dir::set", " ", 5,0));
  q50 = enqueue(q50,lexem_new("flags", " ", 6, 0));
  q50 = enqueue(q50,lexem_new("integer::hex", " ", 7, 1));
  q50 = enqueue(q50,lexem_new("newline", " ", 8, 1));

  q50 = enqueue(q50,lexem_new("dir::set", " ", 9, 2));
  q50 = enqueue(q50,lexem_new("filename", " ", 10, 1));
  q50 = enqueue(q50,lexem_new("string", " ", 11, 1));
  q50 = enqueue(q50,lexem_new("newline", " ", 12, 1));

  q50 = enqueue(q50,lexem_new("dir::set", " ", 13, 2));
  q50 = enqueue(q50,lexem_new("name", " ", 14, 1));
  q50 = enqueue(q50,lexem_new("string", " ", 15, 1));
  q50 = enqueue(q50,lexem_new("newline", " ", 16, 1));

  q50 = enqueue(q50,lexem_new("dir::set", " ", 21, 2));
  q50 = enqueue(q50,lexem_new("stack_size", " ", 22, 1));
  q50 = enqueue(q50,lexem_new("integer::dec", " ", 23, 1));
  q50 = enqueue(q50,lexem_new("newline", " ", 24, 1));

  q50 = enqueue(q50,lexem_new("dir::set", " ", 25, 2));
  q50 = enqueue(q50,lexem_new("arg_count", " ", 26, 1));
  q50 = enqueue(q50,lexem_new("integer::dec", " ", 27, 1));
  q50 = enqueue(q50,lexem_new("newline", " ", 28, 1));

  lexems50 = queue_to_list(q50);
  test_assert(parse_set_directives(&lexems50)==0,"le test pour parse_set_directives sans optionals passe");
  list_delete(lexems50,lexem_delete);

}

// ⟨prologue⟩ : := ⟨set-directives⟩ ⟨interned-strings⟩ ⟨constants⟩ [⟨names⟩] [⟨varnames⟩] [⟨freevars⟩] [⟨cellvars⟩]
void test_parse_prologue(){

  //Including optionals
  list_t lexems51=list_new();
  queue_t q51 = queue_new();
  // set-directives
  q51 = enqueue(q51, lexem_new("dir::set", " ", 1, 0));
  q51 = enqueue(q51,lexem_new("version_pyvm", " ", 2, 0));
  q51 = enqueue(q51,lexem_new("integer::dec", " ", 3, 0));
  q51 = enqueue(q51,lexem_new("newline", " ", 4, 0));

  q51 = enqueue(q51,lexem_new("dir::set", " ", 5,0));
  q51 = enqueue(q51,lexem_new("flags", " ", 6, 0));
  q51 = enqueue(q51,lexem_new("integer::hex", " ", 7, 1));
  q51 = enqueue(q51,lexem_new("newline", " ", 8, 1));

  q51 = enqueue(q51,lexem_new("dir::set", " ", 9, 2));
  q51 = enqueue(q51,lexem_new("filename", " ", 10, 1));
  q51 = enqueue(q51,lexem_new("string", " ", 11, 1));
  q51 = enqueue(q51,lexem_new("newline", " ", 12, 1));

  q51 = enqueue(q51,lexem_new("dir::set", " ", 13, 2));
  q51 = enqueue(q51,lexem_new("name", " ", 14, 1));
  q51 = enqueue(q51,lexem_new("string", " ", 15, 1));
  q51 = enqueue(q51,lexem_new("newline", " ", 16, 1));

  q51 = enqueue(q51,lexem_new("dir::set", " ", 17, 2));
  q51 = enqueue(q51,lexem_new("source_size", " ", 18, 1));
  q51 = enqueue(q51,lexem_new("integer::dec", " ", 19, 1));
  q51 = enqueue(q51,lexem_new("newline", " ", 20, 1));

  q51 = enqueue(q51,lexem_new("dir::set", " ", 21, 2));
  q51 = enqueue(q51,lexem_new("stack_size", " ", 22, 1));
  q51 = enqueue(q51,lexem_new("integer::dec", " ", 23, 1));
  q51 = enqueue(q51,lexem_new("newline", " ", 24, 1));

  q51 = enqueue(q51,lexem_new("dir::set", " ", 25, 2));
  q51 = enqueue(q51,lexem_new("arg_count", " ", 26, 1));
  q51 = enqueue(q51,lexem_new("integer::dec", " ", 27, 1));
  q51 = enqueue(q51,lexem_new("newline", " ", 28, 1));

  //interned-strings
  q51 = enqueue(q51, lexem_new("dir::interned", " ", 29, 2));
  q51 = enqueue(q51,lexem_new("newline", " ", 30, 0));
  q51 = enqueue(q51,lexem_new("string", " ", 31, 1));
  q51 = enqueue(q51,lexem_new("newline", " ", 32, 1));

  //constants
  q51 = enqueue(q51, lexem_new("dir::consts", " ", 33, 2));
  q51 = enqueue(q51,lexem_new("newline", " ", 34, 0));
  q51 = enqueue(q51,lexem_new("string", " ", 35, 1));
  q51 = enqueue(q51,lexem_new("newline"," ", 36, 1));

  //names
  q51 = enqueue(q51, lexem_new("dir::names", " ", 37, 2));
  q51 = enqueue(q51,lexem_new("newline", " ", 38, 0));

  //varnames
  q51 = enqueue(q51, lexem_new("dir::varnames", " ", 39, 2));
  q51 = enqueue(q51,lexem_new("newline", " ", 40, 0));

  //freevars
  q51 = enqueue(q51, lexem_new("dir::freevars", " ", 41, 2));
  q51 = enqueue(q51,lexem_new("newline", " ", 42, 0));

  //cellvars
  q51 = enqueue(q51, lexem_new("dir::cellvars", " ", 43, 2));
  q51 = enqueue(q51,lexem_new("newline", " ", 44, 0));


  lexems51 = queue_to_list(q51);
  test_assert(parse_prologue(&lexems51)==0,"le test pour parse_prologue avec tout les directives passe");
  list_delete(lexems51,lexem_delete);


  //Not including optionals
  list_t lexems52=list_new();
  queue_t q52 = queue_new();
  // set-directives
  q52 = enqueue(q52, lexem_new("dir::set", " ", 1, 0));
  q52 = enqueue(q52,lexem_new("version_pyvm", " ", 2, 0));
  q52 = enqueue(q52,lexem_new("integer::dec", " ", 3, 0));
  q52 = enqueue(q52,lexem_new("newline", " ", 4, 0));

  q52 = enqueue(q52,lexem_new("dir::set", " ", 5,0));
  q52 = enqueue(q52,lexem_new("flags", " ", 6, 0));
  q52 = enqueue(q52,lexem_new("integer::hex", " ", 7, 1));
  q52 = enqueue(q52,lexem_new("newline", " ", 8, 1));

  q52 = enqueue(q52,lexem_new("dir::set", " ", 9, 2));
  q52 = enqueue(q52,lexem_new("filename", " ", 10, 1));
  q52 = enqueue(q52,lexem_new("string", " ", 11, 1)); 
  q52 = enqueue(q52,lexem_new("newline", " ", 12, 1));

  q52 = enqueue(q52,lexem_new("dir::set", " ", 13, 2));
  q52 = enqueue(q52,lexem_new("name", " ", 14, 1));
  q52 = enqueue(q52,lexem_new("string", " ", 15, 1));
  q52 = enqueue(q52,lexem_new("newline", " ", 16, 1));

  q52 = enqueue(q52,lexem_new("dir::set", " ", 21, 2));
  q52 = enqueue(q52,lexem_new("stack_size", " ", 22, 1));
  q52 = enqueue(q52,lexem_new("integer::dec", " ", 23, 1));
  q52 = enqueue(q52,lexem_new("newline", " ", 24, 1));

  q52 = enqueue(q52,lexem_new("dir::set", " ", 25, 2));
  q52 = enqueue(q52,lexem_new("arg_count", " ", 26, 1));
  q52 = enqueue(q52,lexem_new("integer::dec", " ", 27, 1));
  q52 = enqueue(q52,lexem_new("newline", " ", 28, 1));

  q52 = enqueue(q52,lexem_new("dir::set", " ", 29, 2));
  q52 = enqueue(q52,lexem_new("kwonly_arg_count", " ", 30, 1));
  q52 = enqueue(q52,lexem_new("integer::dec", " ", 31, 1));
  q52 = enqueue(q52,lexem_new("newline", " ", 32, 1));

  q52 = enqueue(q52,lexem_new("dir::set", " ", 33, 2));
  q52 = enqueue(q52,lexem_new("posonly_arg_count", " ", 34, 1));
  q52 = enqueue(q52,lexem_new("integer::dec", " ", 35, 1));
  q52 = enqueue(q52,lexem_new("newline", " ", 36, 1));

  //interned-strings
  q52 = enqueue(q52,lexem_new("dir::interned", " ", 29, 2));
  q52 = enqueue(q52,lexem_new("newline", " ", 30, 0));
  q52 = enqueue(q52,lexem_new("string", " ", 31, 1));
  q52 = enqueue(q52,lexem_new("newline", " ", 32, 1));

  // constants
  q52 = enqueue(q52,lexem_new("dir::consts", " ", 33, 2));
  q52 = enqueue(q52,lexem_new("newline", " ", 34, 0));
  q52 = enqueue(q52,lexem_new("string", " ", 35, 1));
  q52 = enqueue(q52,lexem_new("newline", " ", 36, 1));

  lexems52 = queue_to_list(q52);
  test_assert(parse_prologue(&lexems52)==0,"le test pour parse_prologue sans optionals passe");
  list_delete(lexems52,lexem_delete);
  
}

// ⟨pys⟩ : := ⟨eol⟩* ⟨prologue⟩ ⟨code⟩
void test_parse_pys(){
  list_t lexems53=list_new();
  queue_t q53 = queue_new();
  //prologue
  // set-directives
  q53 = enqueue(q53, lexem_new("newline", " ", 1, 0));
  q53 = enqueue(q53, lexem_new("newline", " ", 1, 0));
  q53 = enqueue(q53, lexem_new("newline", " ", 1, 0));

  q53 = enqueue(q53, lexem_new("dir::set", " ", 1, 0));
  q53 = enqueue(q53,lexem_new("version_pyvm", " ", 2, 0));
  q53 = enqueue(q53,lexem_new("integer::dec", " ", 3, 0));
  q53 = enqueue(q53,lexem_new("newline", " ", 4, 0));

  q53 = enqueue(q53,lexem_new("dir::set", " ", 5,0));
  q53 = enqueue(q53,lexem_new("flags", " ", 6, 0));
  q53 = enqueue(q53,lexem_new("integer::hex", " ", 7, 1));
  q53 = enqueue(q53,lexem_new("newline", " ", 8, 1));

  q53 = enqueue(q53,lexem_new("dir::set", " ", 9, 2));
  q53 = enqueue(q53,lexem_new("filename", " ", 10, 1));
  q53 = enqueue(q53,lexem_new("string", " ", 11, 1));
  q53 = enqueue(q53,lexem_new("newline", " ", 12, 1));

  q53 = enqueue(q53,lexem_new("dir::set", " ", 13, 2));
  q53 = enqueue(q53,lexem_new("name", " ", 14, 1));
  q53 = enqueue(q53,lexem_new("string", " ", 15, 1));
  q53 = enqueue(q53,lexem_new("newline", " ", 16, 1));

  q53 = enqueue(q53, lexem_new("dir::set", " ", 17, 2));
  q53 = enqueue(q53,lexem_new("source_size", " ", 18, 1));
  q53 = enqueue(q53,lexem_new("integer::dec", " ", 19, 1));
  q53 = enqueue(q53,lexem_new("newline", " ", 20, 1));

  q53 = enqueue(q53,lexem_new("dir::set", " ", 21, 2));
  q53 = enqueue(q53,lexem_new("stack_size", " ", 22, 1));
  q53 = enqueue(q53,lexem_new("integer::dec", " ", 23, 1));
  q53 = enqueue(q53,lexem_new("newline", " ", 24, 1));

  q53 = enqueue(q53,lexem_new("dir::set", " ", 25, 2));
  q53 = enqueue(q53,lexem_new("arg_count", " ", 26, 1));
  q53 = enqueue(q53,lexem_new("integer::dec", " ", 27, 1));
  q53 = enqueue(q53,lexem_new("newline", " ", 28, 1));

  //interned-strings
  q53 = enqueue(q53,lexem_new("dir::interned", " ", 29, 2));
  q53 = enqueue(q53,lexem_new("newline", " ", 30, 0));
  q53 = enqueue(q53,lexem_new("string", " ", 31, 1));
  q53 = enqueue(q53,lexem_new("newline", " ", 32, 1));

  //constants
  q53 = enqueue(q53, lexem_new("dir::consts", " ", 33, 2));
  q53 = enqueue(q53,lexem_new("newline", " ", 34, 0));
  q53 = enqueue(q53,lexem_new("string", " ", 35, 1));
  q53 = enqueue(q53,lexem_new("newline"," ", 36, 1));

  //code 
  q53 = enqueue(q53, lexem_new("dir::text", " ", 37, 2));
  q53 = enqueue(q53,lexem_new("newline", " ", 38, 0));

  lexems53 = queue_to_list(q53);
  test_assert(parse_pys(&lexems53)==0,"le test pour parse_pys avec tout les directives passe");
  list_delete(lexems53,lexem_delete);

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
    test_interned_strings();
    test_parse_set_posonly_arg_count();
    test_parse_set_kwonly_arg_count();
    test_parse_set_arg_count();
    test_parse_set_stack_size();
    test_parse_set_source_size();
    test_parse_set_name();
    test_parse_set_filename();
    test_parse_set_flags();
    test_parse_set_version_pyvm();
    test_parse_set_directives();
    test_parse_prologue();
    test_parse_pys();
    exit(EXIT_SUCCESS);
}


