/**
 * @file regexp.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief regexp
 *
 * regexp code, as in the project's pdf document
 *
 */

#include <stdio.h>
#include <pyas/all.h>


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
//   if (NULL == regexp_str) {
//     return NULL;
//   }
//   queue_t q = queue_new();
//   chargroup_t cg = chargroup_new();
//   for (int i = 0; regexp_str[i] != '\0'; i++) {
//     if (regexp_str[i] == '.') {
//       chargroup_add_all_chars(cg);
//     } else if (regexp_str[i] == '*') {
//       chargroup_set_operator(cg, OPERATOR_STAR);
//     } else if (regexp_str[i] == '?') {
//       chargroup_set_operator(cg, OPERATOR_QUESTION);
//     } else if (regexp_str[i] == '+') {
//       chargroup_set_operator(cg, OPERATOR_PLUS);
//     } else {
//       chargroup_add_char(cg, regexp_str[i]);
//       if (regexp_str[i + 1] == '*' || regexp_str[i + 1] == '?' || regexp_str[i + 1] == '+') {
//         i++; 
//         if (regexp_str[i] == '*') {
//           chargroup_set_operator(cg, OPERATOR_STAR);
//         } else if (regexp_str[i] == '?') {
//           chargroup_set_operator(cg, OPERATOR_QUESTION);
//         } else if (regexp_str[i] == '+') {
//           chargroup_set_operator(cg, OPERATOR_PLUS);
//         }
//       }
//     }
//     q = enqueue(q, cg);
    
//     cg = chargroup_new();
//   }
//   chargroup_delete_cb(cg); 
//   return queue_to_list(q); 
// }


list_t re_read(char* regexp_str) {
    if (NULL == regexp_str) {
        return NULL;
    }
    queue_t q = queue_new();
    chargroup_t cg = chargroup_new();

<<<<<<< HEAD

  if (regexp_str[0] == '*' || regexp_str[0] == '?' || regexp_str[0] == '+') {
    chargroup_delete_cb(cg);
    return NULL;
  }

  for (int i = 0; regexp_str[i] != '\0'; i++) {
    if (regexp_str[i] == '\\') {
      i++;
      if (regexp_str[i] == '\0') {
        chargroup_delete_cb(cg);
        return NULL;
      }
      chargroup_add_char(cg, regexp_str[i]);
    } else if (regexp_str[i] == '.') {
      chargroup_add_all_chars(cg);
    } else if (regexp_str[i] == '*' || regexp_str[i] == '?' || regexp_str[i] == '+') {
      if (i == 0 || regexp_str[i - 1] == '*' || regexp_str[i - 1] == '?' || regexp_str[i - 1] == '+') {
=======
    // Vérifier si l'expression commence par un opérateur
    if (regexp_str[0] == '*' || regexp_str[0] == '?' || regexp_str[0] == '+') {
>>>>>>> 5c8eb09 (	modified:   src/regexp.c)
        chargroup_delete_cb(cg);
        return NULL;
    }
<<<<<<< HEAD
    q = enqueue(q, cg);
    cg = chargroup_new();
  }
  chargroup_delete_cb(cg);
  return queue_to_list(q);
}
=======

    for (int i = 0; regexp_str[i] != '\0'; i++) {
        if (regexp_str[i] == '.') {
            chargroup_add_all_chars(cg);
        } else if (regexp_str[i] == '*' || regexp_str[i] == '?' || regexp_str[i] == '+') {
            // Vérifier si un opérateur est utilisé seul ou suit un autre opérateur
            if (i == 0 || regexp_str[i - 1] == '*' || regexp_str[i - 1] == '?' || regexp_str[i - 1] == '+') {
                chargroup_delete_cb(cg);
                return NULL;
            }
            if (regexp_str[i] == '*') {
                chargroup_set_operator(cg, OPERATOR_STAR);
            } else if (regexp_str[i] == '?') {
                chargroup_set_operator(cg, OPERATOR_QUESTION);
            } else if (regexp_str[i] == '+') {
                chargroup_set_operator(cg, OPERATOR_PLUS);
            }
        } else if (regexp_str[i] == '[') {
            // Gérer les groupes de caractères entre crochets
            i++;  // Passer le crochet ouvrant
            while (regexp_str[i] != ']' && regexp_str[i] != '\0') {
                if (regexp_str[i + 1] == '-' && regexp_str[i + 2] != '\0' && regexp_str[i + 2] != ']') {
                    // Gérer une plage comme [a-z]
                    chargroup_add_all_chars_between(cg, regexp_str[i], regexp_str[i + 2]);
                    i += 2;  // Avancer après la plage
                } else {
                    // Ajouter un caractère individuel
                    chargroup_add_char(cg, regexp_str[i]);
                }
                i++;
            }
            if (regexp_str[i] != ']') {
                fprintf(stderr, "Erreur : Crochet fermant manquant.\n");
                chargroup_delete_cb(cg);
                return NULL;
            }
        } else {
            // Ajouter un caractère simple
            chargroup_add_char(cg, regexp_str[i]);

            // Vérifier si un opérateur suit le caractère
            if (regexp_str[i + 1] == '*' || regexp_str[i + 1] == '?' || regexp_str[i + 1] == '+') {
                i++;
                if (regexp_str[i] == '*') {
                    chargroup_set_operator(cg, OPERATOR_STAR);
                } else if (regexp_str[i] == '?') {
                    chargroup_set_operator(cg, OPERATOR_QUESTION);
                } else if (regexp_str[i] == '+') {
                    chargroup_set_operator(cg, OPERATOR_PLUS);
                }
            }
        }
        q = enqueue(q, cg);
        cg = chargroup_new();  // Réinitialiser le groupe pour le prochain ensemble
    }

    chargroup_delete_cb(cg);  // Libérer le dernier groupe inutilisé
    return queue_to_list(q);
}


>>>>>>> 5c8eb09 (	modified:   src/regexp.c)

void re_print(list_t regexp) {
  list_t l = regexp;
  while( ! nilp(l) ) {
    chargroup_print( car(l) );
    l = cdr(l);
  }
}

