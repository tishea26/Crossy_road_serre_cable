/** stack - A simple stack implementation.
 *
 */

 #ifndef CROSSY_CORE_UTILS_STACK_H
 #define CROSSY_CORE_UTILS_STACK_H
 
 #include <stdbool.h>
 #include <stddef.h>
 
 #include "core/map.h"
 
 /* A node of the stack */
 typedef struct CrossyMapStackNode {
     /* The value of the node */
     CrossyMap *value;
     /* The next node in the stack */
     struct CrossyMapStackNode *next;
 } CrossyMapStackNode;
 
 typedef struct {
     /* The first node of the stack */
     CrossyMapStackNode *first;
     /* The size (number of elements) of the stack */
     size_t size;
 } CrossyMapStack;
 
 /* Create a new empty stack */
 CrossyMapStack *crossy_create_stack(void);
 /* Free the stack node */
 void crossy_destroy_stack_node(CrossyMapStackNode *node);
 /* Free the stack and all its elements */
 void crossy_destroy_stack(CrossyMapStack *stack);
 /* Push a new element on the stack */
 void crossy_stack_push(CrossyMapStack *stack, CrossyMap *value);
 /* Pop an element from the top of the stack */
 CrossyMap *crossy_stack_pop(CrossyMapStack *stack);
 /* Peek at an element from the top of the stack (not deleting it) */
 CrossyMap *crossy_stack_peek(CrossyMapStack *stack);
 /* Check if the stack is empty or not */
 bool crossy_stack_is_empty(CrossyMapStack *stack);
 
 #endif // CROSSY_CORE_UTILS_STACK_H
 