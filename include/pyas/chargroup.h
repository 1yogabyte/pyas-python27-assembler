/**
 * @file chargroup.h
 * @brief General include for chargroup
 *
 * General include for chargroup, as in the project's pdf document
 */

#ifndef _CHARGROUP_H_
#define _CHARGROUP_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  OPERATOR_NONE,
  OPERATOR_STAR,
  OPERATOR_QUESTION,
  OPERATOR_PLUS
} chargroup_operator_e;

// @TODO Faire un type opaque...
struct chargroup {
  char set[128]; // ou char set[256] . Un tableau de booléen indexé par un caractère
  chargroup_operator_e operator; // Utilisation de l'énumération pour les opérateurs
  int chapeau; //indique la présence d'un ^ (1) ou non (0 par défaut)
};

typedef struct chargroup * chargroup_t;

// Alloue un groupe de caractère, initialement
// sans caractère et sans operateur *
chargroup_t chargroup_new();

// Libère la mémoire d'un groupe de caractère
// PRECONDITION cg != NULL
void chargroup_delete(chargroup_t cg);

// Affiche la chargroup, au format donné dans le sujet
// Les caractères spéciaux (comme BELL, code ASCII 7)
// seront affichés avec le symbole € (code ASCI 128)
// PRECONDITION cg != NULL
void chargroup_print(chargroup_t cg);

// Ajoute le caractère de code ASCII c dans le chargroup cg
// PRECONDITION cg != NULL
// PRECONDITION : 0<=c
void chargroup_add_char(chargroup_t cg, char c);

// Ajoute les caractères de code ASCII c1 à c2 dans le chargroup cg
// PRECONDITION cg != NULL
// PRECONDITION : 0<=c1 et c2
// PRECONDITION : c1<c2
void chargroup_add_all_chars_between(chargroup_t cg, char c1, char c2) ;

// Ajoute tous les caractères (ASCII 0 à 128) du chargroup cg
// PRECONDITION cg != NULL
// (utile pour l'opérateur point ".")
void chargroup_add_all_chars(chargroup_t cg);

//ajouter plusieurs caractères à un chargroup à partir d'une chaîne de caractères
//precondition cg != NULL et list != NULL
void chargroup_add_list(chargroup_t cg, const char* list);

// Retourne "vrai" (1) si le caractère c est dans le chargroup, "faux" (0) sinon
// PRECONDITION cg != NULL
// PRECONDITION : 0<=c
int chargroup_has_char(chargroup_t cg, char c);

<<<<<<< Updated upstream
//vérifie si tous les caractères de la liste sont dans le chargroup
//retourne 1 si tous les caractères sont présents, 0 sinon
int chargroup_has_list(chargroup_t cg, const char *list);
=======
// Retourne "vrai" (1) si les caractères de c1 à c2 sont dans le chargroup, "faux" (0) sinon
// PRECONDITION cg != NULL
// PRECONDITION : 0<=c1 et c2
int chargroup_has_all_chars_between(chargroup_t cg, char c1, char c2);
>>>>>>> Stashed changes

// Allume l'opérateur spécifié
// PRECONDITION cg != NULL
void chargroup_set_operator(chargroup_t cg, chargroup_operator_e op);

// Retourne l'opérateur activé dans le chargroup cg
// PRECONDITION cg != NULL
chargroup_operator_e chargroup_get_operator(chargroup_t cg);

// Inverse les booléens de set du char s'il y a un ^
// PRECONDITION cg != NULL
void chargroup_inv(chargroup_t cg);

// Ajoute un chapeau au chargroup
// PRECONDITION cg != NULL
chargroup_set_chapeau(chargroup_t cg, int chap);

// Affiche la chargroup inversé, au format donné dans le sujet
// Les caractères spéciaux (comme BELL, code ASCII 7)
// seront affichés avec le symbole € (code ASCI 128)
// PRECONDITION cg != NULL
void chargroup_chapeau_print(chargroup_t cg);










////////
// Fonctions callback pour le cas ou des chargroup
// sont placés dans des listes chaînées génériques
////////

// Fonction "callback" de libération mémoire
int chargroup_delete_cb(void * cg);

// Fonction "callback" d'affichage d'un groupe de caractères
int chargroup_print_cb(void * cg);



#ifdef __cplusplus
}
#endif

#endif /* _CHARGROUP_H_ */
