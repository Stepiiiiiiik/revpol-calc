#pragma once

#include "list.h"

struct stack {
    size_t size;
    struct stack_node *last;
};

struct stack_node {
    struct linked_list *list;
    struct stack_node *prev;
};

struct stack *stack_init(void);

int stack_push_back(struct stack *stack, struct linked_list *element);

struct linked_list *stack_pop_back(struct stack *stack);

int8_t stack_is_empty(struct stack *stack);

void stack_free(struct stack *stack);
