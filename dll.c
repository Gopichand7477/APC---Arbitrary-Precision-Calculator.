#include "apc.h"

void insert_first(Number *num, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return;

    new->data = data;
    new->prev = NULL;
    new->next = num->head;

    if (num->head != NULL)
        num->head->prev = new;
    else
        num->tail = new;

    num->head = new;
}

void insert_last(Number *num, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return;

    new->data = data;
    new->next = NULL;
    new->prev = num->tail;

    if (num->tail != NULL)
        num->tail->next = new;
    else
        num->head = new;

    num->tail = new;
}

void delete_first(Number *num)
{
    if (num->head == NULL)
        return;

    Dlist *temp = num->head;

    num->head = temp->next;

    if (num->head != NULL)
        num->head->prev = NULL;
    else
        num->tail = NULL;

    free(temp);
}

void delete_last(Number *num)
{
    if (num->tail == NULL)
        return;

    Dlist *temp = num->tail;

    num->tail = temp->prev;

    if (num->tail != NULL)
        num->tail->next = NULL;
    else
        num->head = NULL;

    free(temp);
}

void free_number(Number *num)
{
    while (num->head != NULL)
        delete_first(num);

    num->sign = 1;
}
