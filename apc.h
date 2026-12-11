#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Dlist;

typedef struct
{
    Dlist *head;
    Dlist *tail;
    int sign;
} Number;

/* DLL functions */
void insert_first(Number *num, int data);
void insert_last(Number *num, int data);
void delete_first(Number *num);
void delete_last(Number *num);
void free_number(Number *num);

/* Number handling */
int read_number(Number *num, const char *str);
void remove_zeros(Number *num);
int compare(Number *a, Number *b);
void print_number(Number *num);

/* Arithmetic operations */
Number add(Number *a, Number *b);
Number subtract(Number *a, Number *b);
Number multiply(Number *a, Number *b);
Number divide(Number *a, Number *b);

#endif
