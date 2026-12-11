#include "apc.h"

int read_number(Number *num, const char *str)
{
    num->head = NULL;
    num->tail = NULL;
    num->sign = 1;

    int i = 0;

    if (str[i] == '-' || str[i] == '+')
    {
        if (str[i] == '-')
            num->sign = -1;

        i++;
    }

    if (str[i] == '\0')
        return 0;

    for (int j = i; str[j] != '\0'; j++)
    {
        if (!isdigit((unsigned char)str[j]))
        {
            free_number(num);
            return 0;
        }
    }

    int len = strlen(str);

    for (int j = len - 1; j >= i; j--)
        insert_last(num, str[j] - '0');

    if (num->head == NULL)
        return 0;

    remove_zeros(num);

    if (num->head->data == 0 && num->head == num->tail)
        num->sign = 1;

    return 1;
}

void remove_zeros(Number *num)
{
    while (num->tail != NULL &&
           num->tail->data == 0 &&
           num->head != num->tail)
    {
        delete_last(num);
    }
}

int compare(Number *a, Number *b)
{
    Dlist *p, *q;

    int count1 = 0, count2 = 0;

    for (p = a->head; p != NULL; p = p->next)
        count1++;

    for (q = b->head; q != NULL; q = q->next)
        count2++;

    if (count1 > count2)
        return 1;

    if (count1 < count2)
        return -1;

    p = a->tail;
    q = b->tail;

    while (p != NULL && q != NULL)
    {
        if (p->data > q->data)
            return 1;

        if (p->data < q->data)
            return -1;

        p = p->prev;
        q = q->prev;
    }

    return 0;
}

void print_number(Number *num)
{
    if (num->sign == -1)
        printf("-");

    Dlist *temp = num->tail;

    while (temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->prev;
    }

    printf("\n");
}
