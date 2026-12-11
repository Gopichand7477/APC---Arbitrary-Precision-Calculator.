#include "apc.h"

/* Addition of two positive magnitudes */
static Number add_mag(Number *a, Number *b)
{
    Number result = {NULL, NULL, 1};

    Dlist *p = a->head;
    Dlist *q = b->head;

    int carry = 0;

    while (p != NULL || q != NULL || carry)
    {
        int sum = carry;

        if (p != NULL)
        {
            sum += p->data;
            p = p->next;
        }

        if (q != NULL)
        {
            sum += q->data;
            q = q->next;
        }

        insert_last(&result, sum % 10);
        carry = sum / 10;
    }

    return result;
}

/* Subtraction: assumes a >= b */
static Number sub_mag(Number *a, Number *b)
{
    Number result = {NULL, NULL, 1};

    Dlist *p = a->head;
    Dlist *q = b->head;

    int borrow = 0;

    while (p != NULL)
    {
        int diff = p->data - borrow;

        if (q != NULL)
        {
            diff -= q->data;
            q = q->next;
        }

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_last(&result, diff);
        p = p->next;
    }

    remove_zeros(&result);

    return result;
}

/* Addition */
Number add(Number *a, Number *b)
{
    Number result;

    if (a->sign == b->sign)
    {
        result = add_mag(a, b);
        result.sign = a->sign;
    }
    else
    {
        int cmp = compare(a, b);

        if (cmp == 0)
        {
            result.head = NULL;
            result.tail = NULL;
            result.sign = 1;
            insert_first(&result, 0);
        }
        else if (cmp > 0)
        {
            result = sub_mag(a, b);
            result.sign = a->sign;
        }
        else
        {
            result = sub_mag(b, a);
            result.sign = b->sign;
        }
    }

    return result;
}

/* Subtraction */
Number subtract(Number *a, Number *b)
{
    Number temp = *b;

    temp.sign = -temp.sign;

    return add(a, &temp);
}

/* Multiplication */
Number multiply(Number *a, Number *b)
{
    Number result = {NULL, NULL, 1};

    int n = 0, m = 0;

    Dlist *p, *q;

    for (p = a->head; p != NULL; p = p->next)
        n++;

    for (q = b->head; q != NULL; q = q->next)
        m++;

    if (n == 0 || m == 0)
    {
        insert_first(&result, 0);
        return result;
    }

    for (int i = 0; i < n + m; i++)
        insert_last(&result, 0);

    p = a->head;

    int i = 0;

    while (p != NULL)
    {
        Dlist *r = result.head;

        for (int k = 0; k < i; k++)
            r = r->next;

        q = b->head;

        int carry = 0;

        while (q != NULL)
        {
            int product = p->data * q->data
                        + r->data + carry;

            r->data = product % 10;
            carry = product / 10;

            q = q->next;
            r = r->next;
        }

        while (carry != 0 && r != NULL)
        {
            int sum = r->data + carry;

            r->data = sum % 10;
            carry = sum / 10;

            r = r->next;
        }

        p = p->next;
        i++;
    }

    result.sign = a->sign * b->sign;

    remove_zeros(&result);

    return result;
}

/* Division */
Number divide(Number *a, Number *b)
{
    Number quotient = {NULL, NULL, 1};
    Number remainder = {NULL, NULL, 1};

    if (b->head == NULL ||
        (b->head == b->tail && b->head->data == 0))
    {
        printf("Error: Division by zero!\n");
        insert_first(&quotient, 0);
        return quotient;
    }

    Dlist *p = a->tail;

    while (p != NULL)
    {
        /* remainder = remainder * 10 + next digit */
        insert_first(&remainder, 0);

        remainder.head->data += p->data;

        remove_zeros(&remainder);

        int digit = 0;

        /* Find quotient digit */
        while (compare(&remainder, b) >= 0)
        {
            Number temp = sub_mag(&remainder, b);

            free_number(&remainder);
            remainder = temp;

            digit++;
        }

        insert_first(&quotient, digit);

        p = p->prev;
    }

    quotient.sign = a->sign * b->sign;

    remove_zeros(&quotient);

    if (quotient.head->data == 0 &&
        quotient.head == quotient.tail)
    {
        quotient.sign = 1;
    }

    free_number(&remainder);

    return quotient;
}