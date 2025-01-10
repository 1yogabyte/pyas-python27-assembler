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

//     char *t = source;

//     while ('\0' != *t && (*t == c || '.' == c)) t++;

//     do {
//         if (re_match(regexp, t, end)) return 1;
//     } while (t-- > source);

//     if (end) *end = source;
//     return 0;
// }

// static int re_match_one_or_more(char c, char *regexp, char *source, char **end) {
//     if ('\0' == *source || (*source != c && '.' != c)) {
//         if (end) *end = source;
//         return 0;
//     }
//     return re_match_zero_or_more(c, regexp, source + 1, end);
// }

// static int re_match_zero_or_one(char c, char *regexp, char *source, char **end) {
//     if (*source == c || '.' == c) {
//         return re_match(regexp, source + 1, end) || re_match(regexp, source, end);
//     }
//     return re_match(regexp, source, end);
// }

// int re_match(char *regexp, char *source, char **end) {
//     if (NULL == source) {
//         if (end) *end = source;
//         return 0;
//     }

//     if (NULL == regexp || '\0' == regexp[0]) {
//         if (end) *end = source;
//         return 1;
//     }

//     // Gestion des opérateurs spéciaux
//     if ('*' == regexp[1]) return re_match_zero_or_more(regexp[0], regexp + 2, source, end);
//     if ('+' == regexp[1]) return re_match_one_or_more(regexp[0], regexp + 2, source, end);
//     if ('?' == regexp[1]) return re_match_zero_or_one(regexp[0], regexp + 2, source, end);

//     // Correspondance de caractère exact ou joker ('.')
//     if ('\0' != *source && ('.' == regexp[0] || *source == regexp[0])) {
//         return re_match(regexp + 1, source + 1, end);
//     }

//     if (end) *end = source;
//     return 0;
// }

/* fonction initiale pour 
static int re_match_crochet(char *c, char *regexp, char *source, char **end) {
  char *t = c; // pinte vers le premier element dans les crochets
  int match; // variable booléen
  while(*t != ']' && *t != '\0') {
    if(*(t+1) == '-' && *(t+2) == ']'){ 
      if(*source >= *t && *source <= *(t+2)) match = 1;
      t += 3;
    }
    else{
      if(*source == *t) match = 1;
      t++;
    }
  }
  if(match) return re_match(regexp, source + 1, end);
  return 0;
} */


static int re_match_zero_or_more(chargroup_t cg, list_t regexp, char *source, char **end, int len, int *error) {
  char *t = source;

  while ('\0' != *t && (chargroup_has_char(cg, *t) || chargroup_has_char(cg, '.'))) t++;

  do {
    if (re_match(regexp, t, end, len, error)) return 1;
  } while (t-- > source);

  if (end) *end = source;
  return 0;
}

static int re_match_one_or_more(chargroup_t cg, list_t regexp, char *source, char **end, int len, int *error) {
  if ('\0' == *source || (!chargroup_has_char(cg, *source) && !chargroup_has_char(cg, '.'))) {
    if (end) *end = source;
    return 0;
  }
  return re_match_zero_or_more(cg, regexp, source + 1, end, len, error);
}


static int re_match_zero_or_one(chargroup_t cg, list_t regexp, char *source, char **end, int len, int *error) {
  if (chargroup_has_char(cg, *source) || chargroup_has_char(cg, '.')) {
    return re_match(regexp, source + 1, end, len, error) || re_match(regexp, source, end, len, error);
  }
  return re_match(regexp, source, end, len, error);
}





int re_match(list_t regexp, char *source, char **end, int len, int *error) {
  if (NULL == source || (len == 0 && *error == 1)) {
    if (end) *end = source;
    return 0;
  }

  if (list_is_empty(regexp) || regexp == NULL) {
    if (end) *end = source;
    return 1;
  }


  chargroup_t cg = (chargroup_t) list_first(regexp);
  list_t cg_next = list_next(regexp); 

  // Gestion des opérateurs spéciaux
  if (chargroup_get_operator(cg) == OPERATOR_STAR) return re_match_zero_or_more(cg, (list_t)cg_next, source, end, len, error);
  if (chargroup_get_operator(cg) == OPERATOR_PLUS) return re_match_one_or_more(cg, (list_t)cg_next,source, end, len, error);
  if (chargroup_get_operator(cg) == OPERATOR_QUESTION) return re_match_zero_or_one(cg, (list_t)cg_next, source, end, len, error);

  
  // Correspondance de caractère exact ou joker ('.')
  if ('\0' != *source && (chargroup_has_char(cg,'.') || chargroup_has_char(cg,*source) )) {
      return re_match((list_t)cg_next, source + 1, end, len, error);
  }

  if (end) *end = source;
  return 0;
}




static int is_operator(char c) {
  return c == '*' || c == '?' || c == '+';
}

static int handle_escape_sequence(char *regexp_str, int *i, chargroup_t cg) {
  (*i)++;
  if (regexp_str[*i] == '\0') {
    return 0;
  }
  if(regexp_str[*i] == 'n') {
    chargroup_add_char(cg, '\n');
  }
  else if(regexp_str[*i] == 't') {
    chargroup_add_char(cg, '\t');
  }
  else if (regexp_str[*i]  == '+' || regexp_str[*i] == '*' || regexp_str[*i] == '?' || 
              regexp_str[*i] == '[' || regexp_str[*i] == ']' 
              || regexp_str[*i] == '\\' || regexp_str[*i] == '^' 
              || regexp_str[*i] == '-' || regexp_str[*i] == '.' || regexp_str[*i] == '"') {
    chargroup_add_char(cg, regexp_str[*i]);
  }
  else {
    fprintf(stderr, "Erreur : invalid expression.\n");
    return 0;
  }
  return 1;
}

static int handle_bracket_expression(char *regexp_str, int *i, chargroup_t cg) {
  (*i)++;
  while (regexp_str[*i] != ']' && regexp_str[*i] != '\0') {
    if (regexp_str[*i] == '\\') {
      if (!handle_escape_sequence(regexp_str, i, cg)) {
        return 0;
      }
    } 
    if (regexp_str[*i] == '[') {
      fprintf(stderr, "Erreur : invalid expression.\n");
      return 0;
    }

    else if (regexp_str[*i + 1] == '-' && regexp_str[*i + 2] != '\0' && regexp_str[*i + 2] != ']') {
      chargroup_add_all_chars_between(cg, regexp_str[*i], regexp_str[*i + 2]);
      (*i) += 2;
    } 
    else if (regexp_str[*i + 1] == '-' && (regexp_str[*i + 2] == '\0' || regexp_str[*i + 2] == ']')) {
      fprintf(stderr, "Erreur : invalid expression.\n");
      return 0;
    }
    else if ((regexp_str[*i - 1] != '\\') && (is_operator(regexp_str[*i]))) {
      fprintf(stderr, "Erreur : invalid expression.\n");
      return 0;
    }
    else {
      chargroup_add_char(cg, regexp_str[*i]);
    }
    (*i)++;
  }
  return regexp_str[*i] == ']';
}

static void handle_operator(char c, chargroup_t cg) {
  if (c == '*') {
    chargroup_set_operator(cg, OPERATOR_STAR);
  } else if (c == '?') {
    chargroup_set_operator(cg, OPERATOR_QUESTION);
  } else if (c == '+') {
    chargroup_set_operator(cg, OPERATOR_PLUS);
  }
}

list_t re_read(char* regexp_str, int *error) {
  if (NULL == regexp_str) {
    return NULL;
  }
  queue_t q = queue_new();
  chargroup_t cg = chargroup_new();

  if (is_operator(regexp_str[0])) {
    chargroup_delete_cb(cg);
    queue_delete(q, chargroup_delete_cb);
    *error = 1;
    return NULL;
  }

  for (int i = 0; regexp_str[i] != '\0'; i++) {
    if (regexp_str[i] == '\\') {
      if (!handle_escape_sequence(regexp_str, &i, cg)) {
        chargroup_delete_cb(cg);
        queue_delete(q, chargroup_delete_cb);
        *error = 1;
        return NULL;
      }
    } 
    else if (regexp_str[i] == '.') {
      chargroup_add_all_chars(cg);
      if (is_operator(regexp_str[i + 1])) {
        i++;
        handle_operator(regexp_str[i], cg);
      }
    }
    else if (regexp_str[i] == '-' ) {
      fprintf(stderr, "Erreur : invalid expression.\n");
      chargroup_delete_cb(cg);
      queue_delete(q, chargroup_delete_cb);
      *error = 1;
      return NULL;
    }

    else if (is_operator(regexp_str[i])) {
      if (i == 0 || is_operator(regexp_str[i - 1])) {
        chargroup_delete_cb(cg);
        queue_delete(q, chargroup_delete_cb);
        *error = 1;
        return NULL;
      }
      handle_operator(regexp_str[i], cg);
    } 
    else if (regexp_str[i] == '[') {
      if (!handle_bracket_expression(regexp_str, &i, cg)) {
        fprintf(stderr, "Erreur : Crochet fermant manquant.\n");
        chargroup_delete_cb(cg);
        queue_delete(q, chargroup_delete_cb);
        *error = 1;
        return NULL;
      }
      if (is_operator(regexp_str[i + 1])) {
        i++;
        handle_operator(regexp_str[i], cg);
      }
    } 
    else if (regexp_str[i] == ']') {
      fprintf(stderr, "Erreur : Crochet fermant sans crochet ouvrant.\n");
      chargroup_delete_cb(cg);
      queue_delete(q, chargroup_delete_cb);
      *error = 1;
      return NULL;
    }
    else {
      if (regexp_str[i] == '^') {
        if(regexp_str[i + 1] == '\0') {
          fprintf(stderr, "Erreur : invalid expression.\n");
          chargroup_delete_cb(cg);
          queue_delete(q, chargroup_delete_cb);
          *error = 1;
          return NULL;
        }
        if(regexp_str[i + 1] == '[') {
          i++;
          chargroup_set_chapeau(cg, 1);
          if (!handle_bracket_expression(regexp_str, &i, cg)) {
            fprintf(stderr, "Erreur : Crochet fermant manquant.\n");
            chargroup_delete_cb(cg);
            queue_delete(q, chargroup_delete_cb);
            *error = 1;
            return NULL;
          }
        }
        else {
          i++;
          chargroup_set_chapeau(cg, 1);
          chargroup_add_char(cg, regexp_str[i]);
        }
        chargroup_inverse(cg);
        if (is_operator(regexp_str[i + 1])) {
          i++;
          handle_operator(regexp_str[i],cg);}
      }
      else {
        chargroup_add_char(cg, regexp_str[i]);
        if (is_operator(regexp_str[i + 1])) {
          i++;
          handle_operator(regexp_str[i], cg);
        }
      }
    }
    q = enqueue(q, cg);
    cg = chargroup_new();
  }

  chargroup_delete_cb(cg);
  return queue_to_list(q);
}

void re_print(list_t regexp) {
  list_t l = regexp;
  while( ! nilp(l) ) {
    chargroup_print( car(l) );
    l = cdr(l);
  }
}

