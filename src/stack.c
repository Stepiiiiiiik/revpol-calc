#include "stack.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define stack_error(...) (fprintf(stderr, __VA_ARGS__))

static struct stack_node *stack_node_init(struct linked_list *list) {
    struct stack_node *node = malloc(sizeof(*node));
    if (!node) {
        stack_error("Cannot allocate memory for new node\n");
        return NULL;
    }
    node->list = list;
    node->prev = NULL;
    return node;
}

struct stack *stack_init(void) {
    struct stack *new_stack = malloc(sizeof(*new_stack));
    if (!new_stack) {
        stack_error("Cannot allocate memory for new stack\n");
        return NULL;
    }
    new_stack->size = 0;
    new_stack->last = NULL;
    return new_stack;
}

int stack_push_back(struct stack *stack, struct linked_list *element) {
    struct stack_node *new_node = stack_node_init(element);
    if (!new_node) {
        return ERROR;
    }
    if (stack->size == 0) {
        stack->last = new_node;
        stack->size++;
        return OK;
    }

    new_node->prev = stack->last;
    stack->last = new_node;
    stack->size++;
    return OK;
}

struct linked_list *stack_pop_back(struct stack *stack) {
    if (stack_is_empty(stack)) {
        return NULL;
    }
    struct linked_list *return_list = stack->last->list;
    struct stack_node *node = stack->last->prev;
    free(stack->last);
    stack->last = node;
    stack->size--;
    return return_list;
}

int8_t stack_is_empty(struct stack *stack) { return stack->size == 0 ? 1 : 0; }

void stack_free(struct stack *stack) {
    struct stack_node *node = stack->last;
    while (node) {
        struct stack_node *next_node = node->prev;
        linked_list_free(node->list);
        free(node);
        node = next_node;
    }
    free(stack);
}
