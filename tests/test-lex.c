#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/all.h>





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
    list_t lexemes = lex("test-data/regexp_file.txt", "test-data/totor.pys");
    // assert(lexemes != NULL);
    list_print(lexemes, lexem_print);
    list_delete(lexemes, lexem_delete);
}



int main() {
    test_regexp_load();
    test_read_source_file();
    test_lex();
    printf("All tests passed.\n");
    return 0;
}