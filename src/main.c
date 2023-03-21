//
// Created by Barış Tan Ünal on 21.03.2023.
//

#include "linkedlist.h"

int main( int argc, char** argv ){

    struct Node *head = NULL;

    struct Node** headPtr = &head;

    insertWord( headPtr, "abc", 5 );
    insertWord( headPtr, "def", 2 );
    insertWord( headPtr, "def", 4);
    insertWord(headPtr, "xyz", 10);
    insertWord( headPtr, "abc", 1);

    //printf( "Size: %d\n", getSize( head ) );

    printList( head );

}

