#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "core/map.h"
#include "stack.h"

CrossyMapStack *crossy_create_stack(void) {
    CrossyMapStack *stack = malloc(sizeof(CrossyMapStack));
    if (stack == NULL) {
        // TODO(anise): Handle memory allocation failure
        return NULL;
    }
    stack->first = NULL;
    stack->size  = 0;
    return stack;
}

void crossy_destroy_stack_node(CrossyMapStackNode *node) {
    if (node == NULL) {
        return;
    }
    crossy_destroy_map(node->value);
    free(node);
}

void crossy_destroy_stack(CrossyMapStack *stack) {
    if (stack == NULL) {
        return;
    }
    CrossyMapStackNode *node = stack->first;
    while (node != NULL) {
        CrossyMapStackNode *next = node->next;
        crossy_destroy_stack_node(node);
        node = next;
    }
    free(stack);
}

void crossy_stack_push(CrossyMapStack *stack, CrossyMap *value) {
    if (stack == NULL) {
        return;
    }
    CrossyMapStackNode *node = malloc(sizeof(CrossyMapStackNode));
    if (node == NULL) {
        // TODO(anise): Handle memory allocation failure
        exit(EXIT_FAILURE);
    }
    node->value  = value;
    node->next   = stack->first;
    stack->first = node;
    stack->size++;
}

CrossyMap *crossy_stack_pop(CrossyMapStack *stack) {
    if (crossy_stack_is_empty(stack)) {
        return NULL;
    }
    CrossyMap          *result = stack->first->value;
    CrossyMapStackNode *next   = stack->first->next;
    if (stack->first != NULL) {
        crossy_destroy_map(stack->first->value);
    }
    crossy_destroy_stack_node(stack->first);
    stack->size--;
    stack->first = next;
    return result;
}

CrossyMap *crossy_stack_peek(CrossyMapStack *stack) {
    return crossy_stack_is_empty(stack) ? NULL : stack->first->value;
}

bool crossy_stack_is_empty(CrossyMapStack *stack) {
    if (stack == NULL) {
        return true;
    }
    return stack->first == NULL;
}
