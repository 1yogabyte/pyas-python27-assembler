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

// @TODO Make this type opaque.
struct chargroup {
  char set[128]; // could also be char set[256], boolean array indexed by character code
  chargroup_operator_e operator; // selected postfix operator
  int chapeau; // indicates whether '^' is present (1) or not (0)
};

typedef struct chargroup * chargroup_t;

// Allocate a new character group, initially
// without characters and with no postfix operator.
chargroup_t chargroup_new();

// Free memory for a character group.
// PRECONDITION cg != NULL
void chargroup_delete(chargroup_t cg);

// Print the character group in the expected project format.
// Special characters (such as BELL, ASCII code 7)
// are rendered with the fallback symbol (ASCII code 128).
// PRECONDITION cg != NULL
void chargroup_print(chargroup_t cg);

// Add ASCII character c to character group cg.
// PRECONDITION cg != NULL
// PRECONDITION : 0<=c
void chargroup_add_char(chargroup_t cg, char c);

// Add ASCII characters from c1 to c2 (inclusive) to cg.
// PRECONDITION cg != NULL
// PRECONDITION : 0<=c1 et c2
// PRECONDITION : c1<c2
void chargroup_add_all_chars_between(chargroup_t cg, char c1, char c2) ;

// Add all ASCII characters (0 to 127) to cg.
// PRECONDITION cg != NULL
// (useful for the dot operator ".")
void chargroup_add_all_chars(chargroup_t cg);

// Add multiple characters from a C string list to cg.
// PRECONDITION cg != NULL and list != NULL
void chargroup_add_list(chargroup_t cg, const char* list);

// Return 1 if character c belongs to cg, 0 otherwise.
// PRECONDITION cg != NULL
// PRECONDITION : 0<=c
int chargroup_has_char(chargroup_t cg, char c);

// Return 1 if all characters in list are present in cg, 0 otherwise.
int chargroup_has_list(chargroup_t cg, const char *list);
// Return 1 if all characters from c1 to c2 are present in cg, 0 otherwise.
// PRECONDITION cg != NULL
// PRECONDITION : 0<=c1 et c2
int chargroup_has_all_chars_between(chargroup_t cg, char c1, char c2);

// Enable the specified postfix operator.
// PRECONDITION cg != NULL
void chargroup_set_operator(chargroup_t cg, chargroup_operator_e op);

// Return the active postfix operator in cg.
// PRECONDITION cg != NULL
chargroup_operator_e chargroup_get_operator(chargroup_t cg);

// Invert boolean values in set when '^' is active.
// PRECONDITION cg != NULL
void chargroup_inverse(chargroup_t cg);

// Set whether '^' is active for this character group.
// PRECONDITION cg != NULL
void chargroup_set_chapeau(chargroup_t cg, int chap);








////////
// Callback helpers when chargroup values
// are stored in generic linked lists.
////////

// Memory release callback.
int chargroup_delete_cb(void * cg);

// Print callback.
int chargroup_print_cb(void * cg);



#ifdef __cplusplus
}
#endif

#endif /* _CHARGROUP_H_ */
