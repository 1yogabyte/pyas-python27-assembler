/**
 * @file regexp.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief regexp
 *
 * regexp code, as in the project's pdf document
 *
 */

#include <stdio.h>
#include <pyas/chargroup.h>
#include <pyas/regexp.h>


static int re_match_zero_or_more( char c, char *regexp, char *source , char **end ) {
  char *t = source;

  while ( '\0' != *t && ( *t == c || '.' == c ) ) t++;

  do {
    if ( re_match( regexp, t, end ) ) return 1;
  } while ( t-- > source );

  if ( end ) *end = source;
  return 0;
}

int re_match( char *regexp, char *source, char **end ) {

  if ( NULL == source ) {
    if ( end ) *end = source;
    return 0;
  }

  if ( NULL == regexp || '\0' == regexp[ 0 ] ) {
    if ( end ) *end = source;
    return 1;
  }
  if ( '*' == regexp[ 1 ] ) {
    return re_match_zero_or_more( regexp[ 0 ], regexp+2, source, end);
  }

  if (   '\0' != *source &&
       ( '.'  == regexp[ 0 ] || *source == regexp[ 0 ] ) ) {
    return re_match( regexp+1, source+1, end );
  }

  if ( end ) *end = source;
  return 0;
}

// list_t re_read(char* regexp_str) {
//   if( NULL == regexp_str ) {
//     return NULL;
//   }
//   list_t l = list_new();
//   for(int i = 0 ; regexp_str[i] != '\0' ; i++) {
//     chargroup_t cg = chargroup_new();
//     if(regexp_str[i] == '.') {
//       chargroup_add_all_chars(cg);
//     } else if(regexp_str[i] == '*') {
//       chargroup_set_operator(cg, OPERATOR_STAR);
//     } else if(regexp_str[i] == '?') {
//       chargroup_set_operator(cg, OPERATOR_QUESTION);
//     } else if(regexp_str[i] == '+') {
//       chargroup_set_operator(cg, OPERATOR_PLUS);
//     } else {
//       chargroup_add_char(cg, regexp_str[i]);
//     }
    
//   }
//   l = cons(cg, l);
//   return l;
// }

list_t re_read(char* regexp_str) {
  if (NULL == regexp_str) {
    return NULL;
  }
  list_t l = nil;
  chargroup_t cg = chargroup_new();
  for (int i = 0; regexp_str[i] != '\0'; i++) {
    if (regexp_str[i] == '.') {
      chargroup_add_all_chars(cg);
    } else if (regexp_str[i] == '*') {
      chargroup_set_operator(cg, OPERATOR_STAR);
    } else if (regexp_str[i] == '?') {
      chargroup_set_operator(cg, OPERATOR_QUESTION);
    } else if (regexp_str[i] == '+') {
      chargroup_set_operator(cg, OPERATOR_PLUS);
    } else {
      chargroup_add_char(cg, regexp_str[i]);
      // Check if the next character is an operator
      if (regexp_str[i + 1] == '*' || regexp_str[i + 1] == '?' || regexp_str[i + 1] == '+') {
        i++; // Skip the operator as it is already handled
        if (regexp_str[i] == '*') {
          chargroup_set_operator(cg, OPERATOR_STAR);
        } else if (regexp_str[i] == '?') {
          chargroup_set_operator(cg, OPERATOR_QUESTION);
        } else if (regexp_str[i] == '+') {
          chargroup_set_operator(cg, OPERATOR_PLUS);
        }
      }
    }
    // Add to the front of the list
    l = cons(cg, l);
    cg = chargroup_new();
  }
  chargroup_delete_cb(cg); // Free the last allocated chargroup
  return reverse_list(l); // Reverse the list before returning
}

void re_print(list_t regexp) {
  list_t l = regexp;
  while( ! nilp(l) ) {
    chargroup_print( car(l) );
    l = cdr(l);
  }
}