#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calculate.h"
#include "list.h"
#include "stack.h"

#define REVPOL 0
#define INFIX 1
#define PARSING_ERROR 2
#define error(...) (fprintf(stderr, __VA_ARGS__))
#define CORRECT_RC 0
#define INCOLLECT_CL_ARGS 1
#define UNSUPPORTED_NOTATION 2
#define UNSUPPORTED_OPERATION 3
#define INPUT_ERROR 4
#define OTHER 5
#define calc_error(...) (fprintf(stderr, __VA_ARGS__))

typedef enum operations { ADD, SUB, MULT } operations;

int parsing_comand_line_args(int argc, char **argv) {
    if (argc != 2) {
        error("Invalid command line arguments\n");
        return PARSING_ERROR;
    }

    if (strcmp(argv[1], "--revpol") != 0 && strcmp(argv[1], "--infix") != 0) {
        error("Invalid command line arguments\n");
        return PARSING_ERROR;
    } else {
        if (strcmp(argv[1], "--revpol") == 0) {
            return REVPOL;
        }

        error("Unsupported notation\n");
        return INFIX;
    }
}

int8_t is_digit(char a) { return (a >= '0' && a <= '9') ? true : false; }

struct linked_list *calculate(struct linked_list *operand_1, struct linked_list *operand_2, operations op) {
    switch (op) {
    case ADD:
        if (operand_1->sign == operand_2->sign) {
            struct linked_list *result = add(operand_1, operand_2);
            return result;
        } else {
            if (operand_1->sign == 1) {
                operand_1->sign = 0;
                struct linked_list *result = sub(operand_2, operand_1);
                return result;
            } else {
                operand_2->sign = 0;
                struct linked_list *result = sub(operand_1, operand_2);
                return result;
            }
        }
        break;
    case SUB:
        if (operand_1->sign != operand_2->sign) {
            if (operand_1->sign == 1) {
                operand_2->sign = 1;
                struct linked_list *result = add(operand_1, operand_2);
                return result;
            } else {
                operand_2->sign = 0;
                struct linked_list *result = add(operand_1, operand_2);
                return result;
            }
        } else {
            struct linked_list *result = sub(operand_1, operand_2);
            return result;
        }
        break;
    case MULT:
        return multiply(operand_1, operand_2);
        break;
    }
    return NULL;
}

int parsing_input(void) {
    int8_t is_numder = false;
    char readed_char = 0;
    int str_index = 0;

    struct stack *stack = stack_init();
    if (!stack) {
        return OTHER;
    }

    struct linked_list *number = NULL;

    operations operation;

    while (readed_char != '\n' && (readed_char = (char)getc(stdin)) != '\n') {
        if (is_numder) {
            if (is_digit(readed_char)) {
                linked_list_push_front(number, readed_char - '0');
            } else {
                if (readed_char != ' ') {
                    error("Invalid character at position %d\n", str_index + 1);
                    if (number) {
                        linked_list_free(number);
                    }
                    stack_free(stack);
                    return INPUT_ERROR;
                }
                linked_list_delete_nulls(number);
                if (stack_push_back(stack, number)) {
                    return OTHER;
                }
                number = NULL;
                is_numder = false;
            }
        } else {
            if (readed_char == ' ') {
                str_index++;
                continue;
            }

            if (is_digit(readed_char)) {
                number = linked_list_init();
                if (!number) {
                    return OTHER;
                }
                linked_list_push_front(number, readed_char - '0');
                is_numder = true;
                str_index++;
                continue;
            }

            switch (readed_char) {
            case '-':
                readed_char = (char)getc(stdin);
                str_index++;
                if (readed_char == '\n') {
                    if (stack->size < 2) {
                        error("Invalid input, operand is missed\n");
                        if (number) {
                            linked_list_free(number);
                        }
                        stack_free(stack);
                        return INPUT_ERROR;
                    }
                    struct linked_list *operand_2 = stack_pop_back(stack);
                    struct linked_list *operand_1 = stack_pop_back(stack);
                    operation = SUB;
                    struct linked_list *result = calculate(operand_1, operand_2, operation);
                    if (stack_push_back(stack, result)) {
                        return OTHER;
                    }
                    result = NULL;
                } else {
                    if (is_digit(readed_char)) {
                        number = linked_list_init();
                        if (!number) {
                            return OTHER;
                        }
                        number->sign = 1;
                        linked_list_push_front(number, readed_char - '0');
                        is_numder = true;
                        str_index++;
                        continue;
                    }

                    if (readed_char == ' ') {
                        if (stack->size < 2) {
                            error("Invalid input, operand is missed\n");
                            if (number) {
                                linked_list_free(number);
                            }
                            stack_free(stack);
                            return INPUT_ERROR;
                        }
                        struct linked_list *operand_2 = stack_pop_back(stack);
                        struct linked_list *operand_1 = stack_pop_back(stack);
                        operation = SUB;
                        struct linked_list *result = calculate(operand_1, operand_2, operation);
                        stack_push_back(stack, result);
                        result = NULL;
                    } else {
                        error("Invalid character at position %d\n", str_index + 1); // todo: print number
                        if (number) {
                            linked_list_free(number);
                        }
                        stack_free(stack);
                        return INPUT_ERROR;
                    }
                }
                break;

            case '+':
                readed_char = (char)getc(stdin);
                str_index++;
                if (readed_char == '\n') {
                    if (stack->size < 2) {
                        error("Invalid input, operand is missed\n");
                        if (number) {
                            linked_list_free(number);
                        }
                        stack_free(stack);
                        return INPUT_ERROR;
                    }

                    struct linked_list *operand_2 = stack_pop_back(stack);
                    struct linked_list *operand_1 = stack_pop_back(stack);
                    operation = ADD;
                    struct linked_list *result = calculate(operand_1, operand_2, operation);
                    stack_push_back(stack, result);
                    result = NULL;
                } else {
                    if (readed_char != ' ') {
                        error("Invalid character at position %d\n ", str_index + 1); // todo: print number
                        if (number) {
                            linked_list_free(number);
                        }
                        stack_free(stack);
                        return INPUT_ERROR;
                    }

                    if (stack->size < 2) {
                        error("Invalid input, operand is missed\n");
                        if (number) {
                            linked_list_free(number);
                        }
                        stack_free(stack);
                        return INPUT_ERROR;
                    }

                    struct linked_list *operand_2 = stack_pop_back(stack);
                    struct linked_list *operand_1 = stack_pop_back(stack);
                    operation = ADD;
                    struct linked_list *result = calculate(operand_1, operand_2, operation);
                    stack_push_back(stack, result);
                    result = NULL;
                }
                break;

            case '*':
                readed_char = (char)getc(stdin);
                str_index++;

                if (readed_char == '\n') {
                    if (stack->size < 2) {
                        error("Invalid input, operand is missed\n");
                        if (number) {
                            linked_list_free(number);
                        }
                        stack_free(stack);
                        return INPUT_ERROR;
                    }

                    struct linked_list *operand_2 = stack_pop_back(stack);
                    struct linked_list *operand_1 = stack_pop_back(stack);
                    operation = MULT;
                    struct linked_list *result = calculate(operand_1, operand_2, operation);
                    stack_push_back(stack, result);
                    result = NULL;
                } else {
                    if (readed_char != ' ') {
                        error(" Invalid character at position % d\n ", str_index + 1);
                        if (number) {
                            linked_list_free(number);
                        }
                        stack_free(stack);
                        return INPUT_ERROR;
                    }

                    if (stack->size < 2) {
                        error("Invalid input, operand is missed\n");
                        if (number) {
                            linked_list_free(number);
                        }
                        stack_free(stack);
                        return INPUT_ERROR;
                    }

                    struct linked_list *operand_2 = stack_pop_back(stack);
                    struct linked_list *operand_1 = stack_pop_back(stack);
                    operation = MULT;
                    struct linked_list *result = calculate(operand_1, operand_2, operation);
                    stack_push_back(stack, result);
                    result = NULL;
                }

                break;

            case '/':
                error("Unsupported operation\n");
                if (number) {
                    linked_list_free(number);
                }
                stack_free(stack);
                return UNSUPPORTED_OPERATION;
                break;
            default:
                error("Invalid character at position %d\n", str_index + 1);
                if (number) {
                    linked_list_free(number);
                }
                stack_free(stack);
                return INPUT_ERROR;
                break;
            }
        }
        str_index++;
    }
    if (number) {
        if (stack_push_back(stack, number)) {
            return OTHER;
        }
        number = NULL;
    }
    if (stack->size != 1) {
        error("Operation symbol is missed\n");
        if (number) {
            linked_list_free(number);
        }
        stack_free(stack);
        return INPUT_ERROR;
    }
    struct linked_list *result = stack_pop_back(stack);
    linked_list_delete_nulls(result);
    linked_list_print(result);
    stack_free(stack);
    linked_list_free(result);
    return 0;
}

int main(int argc, char **argv) {
    int parsing_rc = parsing_comand_line_args(argc, argv);
    if (parsing_rc != REVPOL) {
        if (parsing_rc == INFIX) {
            return UNSUPPORTED_NOTATION;
        } else {
            return INCOLLECT_CL_ARGS;
        }
    }

    return parsing_input();
}
