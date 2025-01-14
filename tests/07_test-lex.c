#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/all.h>





void test_regexp_load() {
    list_t l = regexp_load("test-data/lex/regexp_file.txt");
    assert(l != NULL);
    // Add more assertions based on the expected content of testfile.txt
    test_oracle_start(stdout);
    list_print(l, regexp_print_callback);
    test_oracle_check_file("le fichier regexp_file est correct","test-data/lex/oracle/regexp_load.orc");
    list_delete(l, regexp_delete);
}

void test_read_source_file_good() {

    char *content;

    // Testing totor_1.pys 
    content = read_source_file("test-data/lex/source/totor_1.pys");
    assert(content != NULL);
    test_oracle_start(stdout);
    printf("%s\n", content);
    test_oracle_check_file("Testing totor_1 GOOD file","test-data/lex/oracle/totor_1_good.orc");
    free(content);

    // Testing totor_2.pys
    content = read_source_file("test-data/lex/source/totor_2.pys");
    assert(content != NULL);
    test_oracle_start(stdout);
    printf("%s\n", content);
    test_oracle_check_file("Testing totor_2 GOOD file","test-data/lex/oracle/totor_2_good.orc");
    free(content);

    // Testing totor_3.pys
    content = read_source_file("test-data/lex/source/totor_3.pys");
    assert(content != NULL);
    test_oracle_start(stdout);
    printf("%s\n", content);
    test_oracle_check_file("Testing totor_3 GOOD file","test-data/lex/oracle/totor_3_good.orc");
    free(content);
}

void test_read_source_file_bad(){

    char *content;

    // // Testing non-existent file
    test_suite("Testing non-existent file");
    test_oracle_start(stderr);
    content = read_source_file("test-data/lex/source/non_existent.pys");
    assert(content == NULL);
    test_oracle_check("Error: Impossible de lire test-data/lex/source/non_existent.pys: No such file or directory", "Impossible de lire test-data/lex/source/non_existent.pys: No such file or directory.");

}

void test_lex() {

    // //test positive 
    list_t lexemes = lex("test-data/lex/regexp_file.txt", "test-data/lex/source/totor_1.pys");
    assert(lexemes != NULL);
    test_oracle_start(stdout);
    list_print(lexemes, lexem_print);
    test_oracle_check_file("le fichier lex_totor_1 est correct","test-data/lex/oracle/lex_totor_1_good.orc");
    list_delete(lexemes,lexem_delete);

    //test positive
    list_t lexemes1= lex("test-data/lex/regexp_file.txt", "test-data/lex/source/totor_2.pys");
    assert(lexemes1 != NULL);
    test_oracle_start(stdout);
    list_print(lexemes1, lexem_print);
    test_oracle_check_file("le fichier lex_totor_2 est correct","test-data/lex/oracle/lex_totor_2_good.orc");
    list_delete(lexemes1,lexem_delete);


    //test négatif
    list_t lexemes2 = lex("test-data/lex/regexp_file.txt", "test-data/lex/source/totor_1_error.pys");
    test_assert(lexemes2 == NULL, "erreur bien detectee");
    list_delete(lexemes2,lexem_delete);

    test_oracle_start(stderr);
    lexemes2 = lex("test-data/lex/regexp_file.txt", "test-data/lex/source/totor_1_error.pys");
    test_oracle_check("le fichier est incorrect", "Error: Invalid input at line 10, column 4");
    list_delete(lexemes2,lexem_delete);

}




int main(int argc, char *argv[]) {

    unit_test(argc, argv);

    test_regexp_load();
    test_read_source_file_good();
    test_read_source_file_bad();
    test_lex();

    printf("All tests passed.\n");
    return 0;
}