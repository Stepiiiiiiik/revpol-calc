#include "list.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define error(...) (fprintf(stderr, __VA_ARGS__))

static struct linked_list_node *list_node_init(uint8_t element) {
    struct linked_list_node *node = malloc(sizeof(*node));
    if (!node) {
        error("Cannot allocate memory for new node\n");
        return NULL;
    }
    node->element = element;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

struct linked_list *linked_list_init(void) {
    struct linked_list *new_list = malloc(sizeof(*new_list));
    if (!new_list) {
        error("Cannot allocate memory for new linked list\n");
        return NULL;
    }
    new_list->size = 0;
    new_list->sign = 0;
    new_list->first = NULL;
    new_list->last = NULL;
    return new_list;
}

int linked_list_push_back(struct linked_list *list, uint8_t element) {
    struct linked_list_node *new_node = list_node_init(element);
    if (!new_node) {
        return ERROR;
    }
    if (list->size == 0) {
        list->first = new_node;
        list->last = new_node;
        list->size++;
        return OK;
    }

    list->last->next = new_node;
    new_node->prev = list->last;
    list->last = new_node;
    list->size++;
    return OK;
}

int linked_list_push_front(struct linked_list *list, uint8_t element) {
    struct linked_list_node *new_node = list_node_init(element);
    if (!new_node) {
        return ERROR;
    }
    if (list->size == 0) {
        list->first = new_node;
        list->last = new_node;
        list->size++;
        return OK;
    }

    list->first->prev = new_node;
    new_node->next = list->first;
    list->first = new_node;
    list->size++;
    return OK;
}

int linked_list_pop_back(struct linked_list *list) {
    if (list->size == 0) {
        return ERROR;
    }

    if (list->size == 1) {
        free(list->first);
        list->first = NULL;
        list->last = NULL;
        list->size = 0;
        return OK;
    }

    struct linked_list_node *new_last = list->last->prev;
    new_last->next = NULL;
    free(list->last);
    list->last = new_last;
    list->size--;
    return OK;
}

int linked_list_pop_front(struct linked_list *list) {
    if (list->size == 0) {
        return ERROR;
    }

    if (list->size == 1) {
        free(list->first);
        list->first = NULL;
        list->last = NULL;
        list->size = 0;
        return OK;
    }

    struct linked_list_node *new_first = list->first->next;
    new_first->prev = NULL;
    free(list->first);
    list->first = new_first;
    list->size--;
    return OK;
}

void linked_list_free(struct linked_list *list) {
    struct linked_list_node *node = list->first;
    while (node) {
        struct linked_list_node *next_node = node->next;
        free(node);
        node = next_node;
    }
    free(list);
}

uint8_t linked_list_compare(struct linked_list *list_1, struct linked_list *list_2) {
    if (list_1->sign != list_2->sign) {
        return list_1->sign == 0 ? BIGGER : SMALLER;
    }

    if (list_1->size != list_2->size) {
        return list_1->sign == 0 ? (list_1->size > list_2->size ? BIGGER : SMALLER)
                                 : (list_1->size > list_2->size ? SMALLER : BIGGER);
    }
    uint8_t sign = list_1->sign;
    struct linked_list_node *list_1_node;
    struct linked_list_node *list_2_node;
    for (list_1_node = list_1->last, list_2_node = list_2->last; list_1_node && list_2_node;
         list_1_node = list_1_node->prev, list_2_node = list_2_node->prev) {
        if (list_1_node->element > list_2_node->element) {
            if (sign == 0) {
                return BIGGER;
            }
            return SMALLER;
        } else {
            if (list_2_node->element > list_1_node->element) {
                if (sign == 0) {
                    return SMALLER;
                }
                return BIGGER;
            }
            continue;
        }
    }
    return EQUALS;
}

void linked_list_print(struct linked_list *list) {
    if (list->size > 0) {
        if (list->sign == 1) {
            printf("-");
        }
        struct linked_list_node *node;
        LINKED_LIST_FOR_EACH(list, node) { printf("%d", node->element); }
        printf("\n");
    }
}

void linked_list_delete_nulls(struct linked_list *list) {
    while (list->last->element == 0 && list->size > 1) {
        linked_list_pop_back(list);
    }
}
