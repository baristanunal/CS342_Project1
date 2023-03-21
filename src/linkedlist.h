/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 14.03.2023
*/

#ifndef CS342_PROJECT1_LINKEDLIST_H
#define CS342_PROJECT1_LINKEDLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 64
struct Node {
    struct Node* next;
    struct Node* prev;
    char word[MAX_WORD_LENGTH];
    int count;
};

int getSize( struct Node* head );

void printList( struct Node* head );

void deallocList( struct Node* head );

void insertWord( struct Node** headPtr, char newWord[], int repetition );

int updateOrder( struct Node* cNode );

void writeFile(char *o_file, struct Node* list, int desiredK);



#endif //CS342_PROJECT1_LINKEDLIST_H
