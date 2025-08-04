#include "calculate.h"

#include <stdio.h>

#include "list.h"

struct linked_list *add(struct linked_list *operand_1, struct linked_list *operand_2) {
    struct linked_list *bigger;
    struct linked_list *smaller;
    uint8_t result_sign = operand_1->sign;
    operand_1->sign = 0;
    operand_2->sign = 0;
    if (linked_list_compare(operand_1, operand_2) == BIGGER) {
        bigger = operand_1;
        smaller = operand_2;
    } else {
        bigger = operand_2;
        smaller = operand_1;
    }

    int from_prev = 0;
    struct linked_list_node *node_smaller = smaller->first;
    struct linked_list_node *node_bigger;
    for (node_bigger = bigger->first; node_bigger; node_bigger = node_bigger->next) {
        if (node_smaller) {
            node_bigger->element = node_bigger->element + node_smaller->element + from_prev;
            from_prev = node_bigger->element / 10;
            node_bigger->element = node_bigger->element % 10;
            node_smaller = node_smaller->next;
        } else {
            node_bigger->element = node_bigger->element + from_prev;
            from_prev = node_bigger->element / 10;
            node_bigger->element = node_bigger->element % 10;
        }
    }
    if (from_prev != 0) {
        linked_list_push_back(bigger, from_prev);
    }

    linked_list_free(smaller);
    bigger->sign = result_sign;
    return bigger;
}

struct linked_list *sub(struct linked_list *operand_1, struct linked_list *operand_2) {
    struct linked_list *bigger;
    struct linked_list *smaller;
    int cmp = linked_list_compare(operand_1, operand_2);
    if (operand_1->sign == 0 && operand_2->sign == 0) {
        if (cmp == BIGGER || cmp == EQUALS) {
            bigger = operand_1;
            smaller = operand_2;
        } else {
            bigger = operand_2;
            smaller = operand_1;
            bigger->sign = 1;
        }
    } else {
        if (cmp == BIGGER || cmp == EQUALS) {
            bigger = operand_2;
            smaller = operand_1;
            bigger->sign = 0;
        } else {
            bigger = operand_1;
            smaller = operand_2;
        }
    }

    struct linked_list_node *node_bigger;
    struct linked_list_node *node_smaller = smaller->first;
    for (node_bigger = bigger->first; node_bigger; node_bigger = node_bigger->next) {
        if (node_smaller) {
            if (node_bigger->element >= node_smaller->element) {
                node_bigger->element -= node_smaller->element;
            } else {
                struct linked_list_node *next_node = node_bigger->next;
                while (next_node->element == 0) {
                    next_node->element = 9;
                    next_node = next_node->next;
                }
                next_node->element -= 1;
                node_bigger->element += 10;
                node_bigger->element -= node_smaller->element;
            }
            node_smaller = node_smaller->next;
        }
    }
    linked_list_delete_nulls(bigger);
    linked_list_free(smaller);
    return bigger;
}

struct linked_list *multiply(struct linked_list *operand_1, struct linked_list *operand_2) {
    uint8_t result_sign = (operand_1->sign + operand_2->sign) % 2;

    operand_1->sign = 0;
    operand_2->sign = 0;

    int cmp = linked_list_compare(operand_1, operand_2);
    struct linked_list *bigger;
    struct linked_list *smaller;
    if (cmp == BIGGER || cmp == EQUALS) {
        bigger = operand_1;
        smaller = operand_2;
    } else {
        bigger = operand_2;
        smaller = operand_1;
    }

    struct linked_list_node *node_bigger;
    struct linked_list_node *node_smaller;
    int i;
    struct linked_list *result = linked_list_init();
    linked_list_push_back(result, 0);
    uint8_t from_prev = 0;

    for (node_smaller = smaller->first, i = 0; node_smaller; node_smaller = node_smaller->next, ++i) {
        struct linked_list *intermediate = linked_list_init();
        for (node_bigger = bigger->first; node_bigger; node_bigger = node_bigger->next) {
            uint8_t new_element = node_bigger->element * node_smaller->element + from_prev;
            from_prev = new_element / 10;
            new_element = new_element % 10;
            linked_list_push_back(intermediate, new_element);
        }
        if (from_prev != 0) {
            linked_list_push_back(intermediate, from_prev);
        }
        for (int j = 0; j < i; ++j) {
            linked_list_push_front(intermediate, 0);
        }
        result = add(result, intermediate);
        from_prev = 0;
    }
    result->sign = result_sign;
    linked_list_delete_nulls(result);
    if (result != operand_1) {
        linked_list_free(operand_1);
    }
    if (result != operand_2) {
        linked_list_free(operand_2);
    }
    return result;
}
