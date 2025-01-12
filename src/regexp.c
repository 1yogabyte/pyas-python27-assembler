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


static int re_match_zero_or_more(chargroup_t cg, list_t regexp, char *source, char **end, int len, int *error) {
  char *t = source;

  while ('\0' != *t && (chargroup_has_char(cg, *t) || chargroup_has_char(cg, '.'))) {
    if (*t == '\n' && !chargroup_has_char(cg, '\n')) {
      break;
    }
    t++;
  }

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

static void handle_operator(char c, chargroup_t cg) {
  if (c == '*') {
    chargroup_set_operator(cg, OPERATOR_STAR);
  } else if (c == '?') {
    chargroup_set_operator(cg, OPERATOR_QUESTION);
  } else if (c == '+') {
    chargroup_set_operator(cg, OPERATOR_PLUS);
  }
}

static int handle_escape_sequence(char *regexp_str, int *i, chargroup_t cg) {
  (*i)++;
  if (regexp_str[*i] == '\0') {
    return 0;
  }
  if(regexp_str[*i] == 'n') {
    chargroup_add_char(cg, '\n');
    if(is_operator(regexp_str[*i + 1])) {
      (*i)++;
      handle_operator(regexp_str[*i], cg);
    }
  }
  else if(regexp_str[*i] == 't') {
    chargroup_add_char(cg, '\t');
    if(is_operator(regexp_str[*i + 1])) {
      (*i)++;
      handle_operator(regexp_str[*i], cg);
    }
  }
  else if (regexp_str[*i]  == '+' || regexp_str[*i] == '*' || regexp_str[*i] == '?' || 
              regexp_str[*i] == '[' || regexp_str[*i] == ']' 
              || regexp_str[*i] == '\\' || regexp_str[*i] == '^' 
              || regexp_str[*i] == '-' || regexp_str[*i] == '.' || regexp_str[*i] == '"') {
    chargroup_add_char(cg, regexp_str[*i]);
    if(is_operator(regexp_str[*i + 1])) {
      (*i)++;
      handle_operator(regexp_str[*i], cg);
    }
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
    else if (regexp_str[*i] == '^') {
      chargroup_set_chapeau(cg, 1);
    }
    else {
      chargroup_add_char(cg, regexp_str[*i]);
    }
    (*i)++;
  }
  if(cg->chapeau == 1) {
    chargroup_inverse(cg);
  }
  return regexp_str[*i] == ']';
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
        else if (regexp_str[i + 1] == '\\') {
          i++;
          chargroup_set_chapeau(cg, 1);
          if (!handle_escape_sequence(regexp_str, &i, cg)) {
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

