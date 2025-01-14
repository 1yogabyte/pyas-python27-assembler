#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/all.h>
#include <unitest/unitest.h>





void test_regexp_load() {
    list_t l = regexp_load("test-data/regexp_file.txt");
    assert(l != NULL);
    // Add more assertions based on the expected content of testfile.txt
    list_print(l, regexp_print_callback);
    list_delete(l, regexp_delete);
}

void test_read_source_file() {
    char *content = read_source_file("test-data/totor.pys");
    assert(content != NULL);
    printf("Source file content:\n%s\n", content);
    free(content);
}

void test_lex() {
  //test positive 
    list_t lexemes = lex("test-data/regexp_file.txt", "test-data/totor.pys");
    assert(lexemes != NULL);
    test_oracle_start(stdout);
    list_print(lexemes, lexem_print);
    test_oracle_check_file("le fichier est correct","./test-data/test1.orc");
    list_delete(lexemes,lexem_delete);


    //test positive
    list_t lexemes1= lex("test-data/regexp_file.txt", "test-data/totor1.pys");
    assert(lexemes1 != NULL);
    test_oracle_start(stdout);
    list_print(lexemes1, lexem_print);
    test_oracle_check_file("le fichier est correct","./test-data/test2.orc");
    list_delete(lexemes1,lexem_delete);


    //test négatif
    test_assert(lex("test-data/regexp_file.txt", "test-data/totor1error.pys") == NULL, "erreur bien detectee");
    test_oracle_start(stderr);
    list_t lexemes2 = lex("test-data/regexp_file.txt", "test-data/totor1error.pys");
    test_oracle_check("le fichier est incorrect", "Error: Invalid input at line 10, column 4");
    list_delete(lexemes2,lexem_delete);
   
}



int main(int argc,char *argv[]) {
    unit_test(argc,argv);
   // test_regexp_load();
    //test_read_source_file();
    test_lex();
    printf("All tests passed.\n");
    return 0;
}
