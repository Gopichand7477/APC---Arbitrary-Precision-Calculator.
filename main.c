#include "apc.h"

int main()
{
    /* Declare input strings and arithmetic operator */
    char num1[10000], num2[10000];
    char op;

    /* Initialize number structures */
    Number a = {NULL, NULL, 1};
    Number b = {NULL, NULL, 1};
    Number result = {NULL, NULL, 1};

    /* Read first number */
    printf("Enter first number: ");
    scanf("%s", num1);

    /* Read arithmetic operator */
    printf("Enter operator (+, -, *, /): ");
    scanf(" %c", &op);

    /* Read second number */
    printf("Enter second number: ");
    scanf("%s", num2);

    /* Convert input strings into linked list numbers */
    if (!read_number(&a, num1) || !read_number(&b, num2))
    {
        printf("Invalid number!\n");
        free_number(&a);
        free_number(&b);
        return 1;
    }

    /* Perform the selected arithmetic operation */
    switch (op)
    {
        case '+':
            result = add(&a, &b);
            break;

        case '-':
            result = subtract(&a, &b);
            break;

        case '*':
            result = multiply(&a, &b);
            break;

        case '/':
            /* Check division by zero */
            if (b.head->data == 0 && b.head == b.tail)
            {
                printf("Division by zero!\n");
                free_number(&a);
                free_number(&b);
                return 1;
            }
            result = divide(&a, &b);
            break;

        default:
            printf("Invalid operator!\n");
            free_number(&a);
            free_number(&b);
            return 1;
    }

    /* Display the final result */
    printf("Result: ");
    print_number(&result);

    /* Release allocated memory */
    free_number(&a);
    free_number(&b);
    free_number(&result);

    return 0;
}
