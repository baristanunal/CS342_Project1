/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 14.03.2023
*/

#include "linkedlist.h"

int getSize( struct Node* head ){
    int size = 0;
    struct Node *temp;
    temp = head;

    while( temp != NULL ){
        temp = temp->next;
        size++;
    }
    return size;
}

void printList( struct Node* head ){

    struct Node *temp;
    temp = head;

    while( temp != NULL ){
        printf( "%s : %d times\n", temp->word, temp->count );
        temp = temp->next;
    }
}

void deallocList( struct Node* head ){
    struct Node* temp;
    while( head != NULL ){
        temp = head;
        head = head->next;
        free( temp );
    }
}

/*
 * INSERT WORD
 * Pre-Condition: All letters in newWord is assumed to be in uppercase.
 */
void insertWord( struct Node** headPtr, char newWord[], int repetition ){

    // 1. List is empty.
    if( *headPtr == NULL ){
        struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
        strcpy( newNode->word, newWord );
        newNode->count = repetition;
        *headPtr = newNode;
        newNode->next = NULL;
        newNode->prev = NULL;
    }
    // 2. List is not empty.
    else {
        // 2.1. This word already exists in the list.
        struct Node* temp = *headPtr;
        while( temp != NULL ){
             if( !strcmp( temp->word, newWord ) ){
                 temp->count += repetition;
                 if( updateOrder( temp ) ){     // returns true if the temp node is the first node
                     *headPtr = temp;
                 }
                 return;
             }
             if( temp->next == NULL ){  // not to lose the temp node for case #2.2.
                 break;
             }
             else {
                 temp = temp->next;
             }
        }

        // 2.2. This word is a new word.
        struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
        temp->next = newNode;

        strcpy( newNode->word, newWord );
        newNode->count = repetition;
        newNode->next = NULL;
        newNode->prev = temp;

        if( updateOrder( newNode ) ){     // returns true if the temp node is the first node
            *headPtr = newNode;
        }
    }
}

/*
 * UPDATE ORDER
 * Pre-Condition: cNode is not NULL.
 */
int updateOrder( struct Node* cNode ){

        struct Node* temp = cNode;

        while( temp->prev != NULL ) {

            // a word that has a higher priority is encountered
            if ((cNode->count < temp->prev->count) ||
                ((cNode->count == temp->prev->count) && strcmp(temp->prev->word, cNode->word) < 0)) {

                // if there is no location change
                if( temp == cNode ){
                    if( temp->prev == NULL ){
                        return 1;
                    }
                    else{
                        return 0;
                    }
                }

                cNode->prev->next = cNode->next;

                if (cNode->next != NULL) {
                    cNode->next->prev = cNode->prev;
                }
                cNode->prev = temp->prev;
                cNode->next = temp;
                temp->prev = cNode;
                cNode->prev->next = cNode;

                return 0;
            }
            temp = temp->prev;
        }

        // cNode should become the first node
        cNode->prev->next = cNode->next;
        if( cNode->next != NULL ){
            cNode->next->prev = cNode->prev;
        }
        cNode->prev = NULL;
        cNode->next = temp;
        temp->prev = cNode;
        return 1;
}


