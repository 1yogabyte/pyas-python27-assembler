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
  q = enqueue(q,lexem_new("newline", " ", 4, 2));
  q = enqueue(q,lexem_new("blank", " ", 1, 0));
   lexems = queue_to_list(q);
  test_assert(parse_eol(&lexems)==0,"le test pour blank passe");
  list_delete(lexems,lexem_delete);
}
void test_parse_isn(){
  list_t lexems1=list_new();
  queue_t q1=queue_new();
  q1 = enqueue(q1,lexem_new("insn::0", " ", 4, 2));
  q1 = enqueue(q1,lexem_new("blank", " ", 1, 0));
  test_assert(parse_insn(&lexems1)==0,"le test pour blank passe");
   lexems1 = queue_to_list(q1);
  list_delete(lexems1,lexem_delete);

}
void test_parse_source_lineno(){
  // {‘dir::line’} {‘blank’} {‘integer::dec’}
  list_t lexems2=list_new();
  queue_t q2=queue_new();
  q2= enqueue(q2,lexem_new("blank", " ", 1, 0));
  q2= enqueue(q2,lexem_new("integer::dec", " ", 1, 1));
  q2= enqueue(q2,lexem_new("dir::line", " ", 2, 2));
  lexems2 = queue_to_list(q2);
  test_assert(parse_source_lineno(&lexems2)==0,"le test pour parse source lineno passe");
  list_delete(lexems2,lexem_delete);

}
void test_parse_label(){
  // {‘symbol’} {‘blank’} {‘colon’}
  list_t lexems3=list_new();
   queue_t q3 = queue_new();
  q3= enqueue(q3,lexem_new("symbol", " ", 2, 2));
  q3= enqueue(q3,lexem_new("blank", " ", 1, 0));
  q3= enqueue(q3,lexem_new("colon", " ", 1, 1));
  lexems3 = queue_to_list(q3);
  test_assert(parse_label(&lexems3)==0,"le test pour parse label passe");
  list_delete(lexems3,lexem_delete);
}
// ⟨insn⟩ | ⟨source-lineno⟩ | ⟨label⟩
void test_parse_assembly_line(){
  list_t lexems4=list_new();
  queue_t q4 = queue_new();
  q4 = enqueue(q4,lexem_new("dir::line", " ", 1, 0));
  q4 = enqueue(q4,lexem_new("colon", " ", 1, 1));
  q4 = enqueue(q4,lexem_new("insn::0", " ", 2, 2));
   lexems4 = queue_to_list(q4);
  test_assert(parse_assembly_line(&lexems4)==0,"le test pour parse label passe");
  list_delete(lexems4,lexem_delete);
  
} 
// {‘dir::text’} ⟨eol⟩ ( ⟨assembly-line⟩ ⟨eol⟩ )*
void test_parse_code(){
  list_t lexems5 =list_new();
  queue_t q5 = queue_new();
  q5 = enqueue(q5,lexem_new("dir::text", " ", 2, 2));
  q5 = enqueue(q5,lexem_new("newline", " ", 1, 0));
  q5 = enqueue(q5,lexem_new("colon", " ", 1, 1));
  q5 = enqueue(q5,lexem_new("blank", " ", 1, 1));
  lexems5 = queue_to_list(q5);
  test_assert(parse_code(&lexems5)==0,"le test pour parse code passe");
  list_delete(lexems5,lexem_delete);
}


// {‘dir::cellvars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
void test_parse_cellvars() {
  list_t lexems6=list_new();
  queue_t q6 = queue_new();
  q6 = enqueue(q6, lexem_new("dir::cellvars", " ", 2, 2));
  q6 = enqueue(q6,lexem_new("newline", " ", 1, 0));
  q6 = enqueue(q6,lexem_new("string", " ", 1, 1));
  q6 = enqueue(q6,lexem_new("blank", " ", 1, 1));

  lexems6 = queue_to_list(q6);
  test_assert(parse_code(&lexems6)==0,"le test pour parse code passe");
  list_delete(lexems6,lexem_delete);

}

























//****************************************************************************




int main(int argc, char *argv[]) {

    unit_test(argc, argv);
    test_parse_eol();
    test_parse_isn();
    test_parse_assembly_line();
    test_parse_cellvars();
    test_parse_code();
    test_parse_label();
    test_parse_source_lineno();
    // test_parse_qq();
    exit(EXIT_SUCCESS);
}


