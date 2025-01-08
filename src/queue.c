/**
 * @file queue.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief Queue.
 *
 * Queue.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h> /* NULL */

#include <pyas/all.h>

/* la structure link_t a été dépalcée dans queue.h pour l'utiliser dans le test queue*/

queue_t queue_new( void ) {
  return NULL;
}

int queue_empty( queue_t q ) {
  return queue_new() == q;
}

queue_t enqueue( queue_t q, void* object ) {
  struct link_t *new = queue_new();
   new=calloc(1,sizeof(*new));

  if(queue_empty(q)) {
    new->next = new;
    new->content = object;
    return new;
  }
  
  if(new==NULL){
    printf("On peut pas ajouter\n");
    return NULL;
  } 
  new->content=object;
  if(queue_empty(q)){
    new->next=new;
  }
  new->next=q->next;
  q->next = new ;
  return new;
}

list_t  queue_to_list( queue_t q ) {
  list_t l = list_new();
  if (!queue_empty(q)) {
    l = q->next;
    q->next = NULL;
  }
  return l;
}

void queue_delete(queue_t q, action_t delete) {
  if (queue_empty(q)) {
    return;
  }

  struct link_t *current = q->next;
  struct link_t *next;

  // Eleement = 1
  if (current == q) {
    if (delete) {
      delete(current->content);
    }
    free(current);
    return;
  }

  // Element > 1
  while (current != q) {
    next = current->next;
    if (delete) {
      delete(current->content);
    }
    free(current);
    current = next;
  }

  if (delete) {
    delete(q->content);
  }
  free(q);
}