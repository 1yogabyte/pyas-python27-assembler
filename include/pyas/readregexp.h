/**
 * @file lexem.h
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief Lexems.
 *
 * Lecture regexp
 */

#ifndef _READRESGEXP_H_
#define _READRESGEXP_H_

#ifdef __cplusplus
extern "C" {
#endif
struct regexp {
  char type[30];      // Type de l'expression régulière .
  char content[30];   // Contenu de l'expression régulière.
};
typedef struct regexp* regexp_t;
#ifdef __cplusplus
}
#endif

#endif /* _READREGEXP_H_ */

