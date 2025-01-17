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


void test_parse_names(){

}

void test_parse_tuple(){

}

void test_parse_list(){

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





//****************************************************************************




int main(int argc, char *argv[]) {

    unit_test(argc, argv);
    // test_parse_eol();
    // test_parse_insn();
    // test_parse_source_lineno();
    // test_parse_label();
    // test_parse_assembly_line();
    // test_parse_code();
    test_parse_cellvars();
    // test_parse_names();
    // test_parse_tuple();
    // test_parse_list();
    // test_parse_constant();
    // test_internded_strings();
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


