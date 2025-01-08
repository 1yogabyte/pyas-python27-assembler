/**
 * @file chargroup.c
 * @brief manipulation des groupes de caractères
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>

#include <pyas/chargroup.h>

chargroup_t chargroup_new() {
  chargroup_t cg = NULL;
  cg = calloc(1, sizeof(*cg));
  if (NULL == cg) {
    fprintf(stderr, "Erreur grave 875***\n");
    exit(1);
  }
  cg->operator = OPERATOR_NONE;
  cg->chapeau = 0;
  return cg;

}

void chargroup_delete(chargroup_t cg) {
  assert(NULL != cg);
  free(cg);
}

void chargroup_inverse(chargroup_t cg){
  assert(NULL != cg);
  if (cg->chapeau == 1) {
    for (int i = 0; i < 128; i++) {
      cg->set[i] = !cg->set[i];
    }
  }
}

void chargroup_print(chargroup_t cg) {
  assert(NULL != cg);
  if(cg->chapeau == 1){
     printf("One not in \"");

    for (int i = 0; i < 128; i++) {
      if (cg->set[i]==0) {
        if (isgraph(i)) {
          printf("%c", i);
        } else if (i == '\n') {
          printf("\\n");
        } else if (i == '\t') {
          printf("\\t");
        } else if (i == ' ') {
          printf(" ");
        } else {
          printf("€");
        }
      }
    }  
  }
  else {
    printf("One in \"");

    for (int i = 0; i < 128; i++) {
      if (cg->set[i]) {
        if (isgraph(i)) {
          printf("%c", i);
        } else if (i == '\n') {
          printf("\\n");
        } else if (i == '\t') {
          printf("\\t");
        } else if (i == ' ') {
          printf(" ");
        } else {
          printf("€");
        }
      }
    }
  }

  printf("\", ");
  switch (cg->operator) {
    case OPERATOR_STAR:
      printf("zero or more times.\n");
      break;
    case OPERATOR_QUESTION:
      printf("zero or one time.\n");
      break;
    case OPERATOR_PLUS:
      printf("one or more times.\n");
      break;
    default:
      printf("one time.\n");
      break;
  }
}


void chargroup_chapeau_print(chargroup_t cg) {
  assert(NULL != cg);
  printf("One not in \"");

  for (int i = 0; i < 128; i++) {
    if (cg->set[i]==0) {
      if (isgraph(i)) {
        printf("%c", i);
      } else if (i == '\n') {
        printf("\\n");
      } else if (i == '\t') {
        printf("\\t");
      } else if (i == ' ') {
        printf(" ");
      } else {
        printf("€");
      }
    }
  }
  printf("\", ");
  switch (cg->operator) {
    case OPERATOR_STAR:
      printf("zero or more times.");
      break;
    case OPERATOR_QUESTION:
      printf("zero or one time.");
      break;
    case OPERATOR_PLUS:
      printf("one or more times.");
      break;
    default:
      printf("one time.");
      break;
  }
}


void chargroup_add_char(chargroup_t cg, char c) {
  assert(NULL != cg);
  assert(c >= 0);
  cg->set[(int)c] = 1;
}

void chargroup_add_all_chars_between(chargroup_t cg, char c1, char c2) {
  assert(NULL != cg);
  assert(c1 >= 0);
  assert(c2 >= 0);
  assert(c1<c2);

  for (int i = (int)c1; i<=(int)c2; i++){
    cg->set[i] = 1;}
}

void chargroup_add_all_chars(chargroup_t cg) {
  assert(NULL != cg);
  for (int i = 0; i < 128; i++) {
    cg->set[i] = 1;
  }
}

void chargroup_add_list(chargroup_t cg, const char* list) {
  assert(NULL != cg);
  assert(NULL != list);
  while (*list) {
    chargroup_add_char(cg, *list);
    list++;
  }
}

int chargroup_has_char(chargroup_t cg, char c) {
  assert(NULL != cg);
  assert(c >= 0);
  return cg->set[(int)c];
} 

int chargroup_has_list(chargroup_t cg, const char *list) {
    assert(NULL != cg);
    assert(NULL != list);

    while (*list) {
        if (!chargroup_has_char(cg, *list)) {
            return 0; //si un caractère n'est pas trouvé, retourne 0
        }
        list++; //avance au caractère suivant
    }
    return 1; //tous les caractères sont présents
}

int chargroup_has_all_chars_between(chargroup_t cg, char c1, char c2) {
  assert(NULL != cg);
  assert(c1 >= 0);
  assert(c2 >= 0);
  assert(c1<c2);
  int verif = 1;
  for (int i = (int)c1; i<=(int)c2; i++){
    if (cg->set[i] == 0){
      verif = 0;
    }
  }
  return verif;
}


void chargroup_set_operator(chargroup_t cg, chargroup_operator_e op) {
  assert(NULL != cg);
  cg->operator = op;
}

chargroup_operator_e chargroup_get_operator(chargroup_t cg) {
  assert(NULL != cg);
  return cg->operator;
}

void chargroup_set_chapeau(chargroup_t cg, int chap){
  assert(NULL != cg);
  assert(chap == 0 || chap == 1);
  cg->chapeau = chap;
}

int chargroup_delete_cb(void *cg) {
  assert(NULL != cg);
  chargroup_delete((chargroup_t)cg);
  return 0;
}

int chargroup_print_cb(void *cg) {
  assert(NULL != cg);
  chargroup_print((chargroup_t)cg);
  return 0;
}
