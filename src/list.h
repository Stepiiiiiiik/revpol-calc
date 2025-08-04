#pragma once

#include <stddef.h>
#include <stdint.h>

#define ERROR 1
#define OK 0
#define SMALLER 0
#define BIGGER 1
#define EQUALS 2
#define LINKED_LIST_FOR_EACH(list, var) for ((var) = ((list)->last); (var); (var) = ((var)->prev))

struct linked_list {
    size_t size;
    struct linked_list_node *first;
    struct linked_list_node *last;
    uint8_t sign;
};

struct linked_list_node {
    uint8_t element;
    struct linked_list_node *next;
    struct linked_list_node *prev;
};

struct linked_list *linked_list_init(void);

int linked_list_push_back(struct linked_list *list, uint8_t element);

int linked_list_push_front(struct linked_list *list, uint8_t element);

int linked_list_pop_back(struct linked_list *list);

int linked_list_pop_front(struct linked_list *list);

void linked_list_free(struct linked_list *list);

uint8_t linked_list_compare(struct linked_list *list_1, struct linked_list *list_2);

void linked_list_print(struct linked_list *list);

void linked_list_delete_nulls(struct linked_list *list);
