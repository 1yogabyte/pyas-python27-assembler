#include <stdlib.h>
#include <stdio.h>

#include <pyas/all.h>


int main ( int argc, char *argv[] ) { 


    if ( argc < 2 ) {
        fprintf( stderr, "Usage :\n\t%s regexp text\n", argv[ 0 ] );
        exit( EXIT_FAILURE );
    }

    list_t l = nil;
    int error = 0;
    l = re_read(argv[1], &error);
    if ( nilp(l) ) {
        fprintf( stderr, "Erreur : regexp invalide.\n" );
        exit( EXIT_FAILURE );
    }

    re_print(l);

    list_delete(l, chargroup_delete_cb);

  exit( EXIT_SUCCESS );
}
