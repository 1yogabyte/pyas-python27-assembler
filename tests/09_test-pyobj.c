#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <pyas/all.h>
#include <pyas/queue.h>
#include <pyas/lexem.h>

void test_pyobj(){
  
  pyobj_t obj1 = pyobj_new(PYOBJ_LIST);
  test_assert(obj1!=NULL, "pyobj__new creates a valid pyobj");
  test_assert(pyobj_get_type(obj1) == PYOBJ_LIST, "pyobj__new creates a valid pyobj of type list" );
  pyobj_delete(obj1);

  pyobj_t obj2 = pyobj_new(PYOBJ_STRING);
  test_assert(obj2!=NULL, "pyobj__new creates a valid pyobj");
  test_assert(pyobj_get_type(obj2) == PYOBJ_STRING, "pyobj__new creates a valid pyobj of type string" );
  pyobj_delete(obj2);

  pyobj_t obj3 = pyobj_new(PYOBJ_CODEBLOCK);
  test_assert(obj3!=NULL, "pyobj__new creates a valid pyobj");
  test_assert(pyobj_get_type(obj3) == PYOBJ_CODEBLOCK, "pyobj__new creates a valid pyobj of type codeblock" );
  pyobj_delete(obj3);

  pyobj_t obj4 = pyobj_new(PYOBJ_NUMBER);
  test_assert(obj4!=NULL, "pyobj__new creates a valid pyobj");
  test_assert(pyobj_get_type(obj4) == PYOBJ_NUMBER, "pyobj__new creates a valid pyobj of list type" );
  pyobj_delete(obj4);

  pyobj_t obj5 = pyobj_new(7);
  test_assert(obj5!=NULL, "pyobj__new creates a valid pyobj");
  test_assert(pyobj_get_type(obj5) == PYOBJ_UNKNOWN, "Does not recognize the type" );
  pyobj_delete(obj5);

}

int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );
  test_pyobj();
  exit( EXIT_SUCCESS );
}
