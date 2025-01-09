/**
 * @file regexp.h
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief General include for regexp
 *
 * General include for regexp, as in the project's pdf document
 */

#ifndef _REGEXP_H_
#define _REGEXP_H_

#include "list.h" // Assuming list_t is defined in list.h

#ifdef __cplusplus
extern "C" {
#endif


  int re_match( list_t regexp , char *source , char **end, int len, int *error );
  // retourne une liste contenant des chargroup_t représentant la regexp regexp_str
  // ou NULL si erreur (regexp invalide)
  // PRECONDITION : regexp_str non NULL
  list_t re_read(char* regexp_str, int *error);
  // affiche une expression régulière encodé sous la forme d'une liste de chargroup_t
  // PRECONDISION regexp non vide.
  void re_print(list_t regexp);


#ifdef __cplusplus
}
#endif

#endif /* _ALL_H_ */
