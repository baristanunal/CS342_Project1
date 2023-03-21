/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 14.03.2023
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <fcntl.h>
#include <ctype.h>

#include "linkedlist.h"

#define S_NAME "shmname"
#define MAX_WORD_LENGTH 64        // max length of a word

char** inFileNames;

typedef struct memNode {
    char word[MAX_WORD_LENGTH];
    int count;
} memNode;

int main(int argc, char *argv[]) {

    // 1. Get the number of words to find and number of input files from the arguments.
    int k = atoi( argv[1] );            // # of words to find,     where: 1 <= k <= 1000
    int fileCount = atoi( argv[3] );    // # of input files,       where: 1 <= N <= 10

    const int WORD_SIZE = sizeof(int) + ( k * sizeof(struct memNode*) );
    const int TOTAL_SIZE = WORD_SIZE * fileCount;

    struct Node* childList = NULL;
    struct Node* parentList = NULL;

    // 2. Allocate memory for global file name array.
    inFileNames = malloc(sizeof(char *) * fileCount);

    if ( inFileNames == 0 ) { // allocation failed
        perror("ERROR: Memory could not be allocated!");
        abort();
    }

    // 3. Write the input names to the global file name array.
    for (int i = 0; i < fileCount; ++i) {
        inFileNames[ i ] = argv[ i + 4 ];
    }

    // 4. Open shared memory.
    int shm_fd;
    shm_fd = shm_open(S_NAME, O_CREAT | O_RDWR, 0666);

    void *memPtr;

    ftruncate(shm_fd, TOTAL_SIZE);

    if (TOTAL_SIZE == 0){   // create an empty file
        writeFile(argv[2], NULL, k);
        return 0;
    }

    // 5. Map the ptr to point to the beginning of the shared memory.
    memPtr = mmap(0, TOTAL_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);

    if (memPtr == MAP_FAILED) {
        printf("Map failed\n");
        return -1;
    }

    // 6. Create "fileCount" number of child processes with fork().
    int pids[fileCount];

    for( int i = 0; i < fileCount; i++ ){

        char word[64];
        FILE* inFile;

        pids[i] = fork();

        // CHILD
        if( pids[i] == 0 ){

            printf( "CHILD | i: %d, child pid: %d, my pid: %d\n", i, pids[i], getpid() );

            inFile = fopen(inFileNames[i], "r");

            if( inFile == NULL ){
                printf("ERROR: Unable to open file with name: %s\n", inFileNames[i]);
            }
            else{
                while (fscanf(inFile, "%s", word) != EOF) {
                    //Convert to scanned word to upper case.
                    char* wordPtr = word;

                    while (*wordPtr) {
                        *wordPtr = toupper((unsigned char) *wordPtr);
                        wordPtr++;
                    }
                    insertWord(&childList, word, 1);
                }
                fclose(inFile);
            }

            memPtr += i * WORD_SIZE;

            // Write the number of words in the list at the beginning.
            *((int *) memPtr) = getSize(childList);
            memPtr += sizeof(int);

            // Create a temporary pointer to traverse the list.
            struct Node *tempPtr = childList;

            // Create a node to insert to the shared memory.
            for (int j = 0; j < k && j < getSize(childList); j++) {

                memNode* tempMemNode = ( memNode* ) ( malloc (sizeof (memNode)));

                tempMemNode->count = tempPtr->count;
                strcpy( tempMemNode->word, tempPtr->word );
                *((memNode *) memPtr) = *tempMemNode;
                memPtr += sizeof(memNode);
                tempPtr = tempPtr->next;
                free(tempMemNode);
            }

            // Deallocate shared memory.
            deallocList(childList);

            // Deallocate global input file name list.
            free(inFileNames);
            exit(0);
        }

        // PARENT
        else if( pids[i] > 0 ){

            if( k == i + 1 ) {
                while( wait(NULL) > 0 );
                printf( "PARENT | i: %d, child pid: %d, my pid: %d\n", i, pids[i], getpid() );

                for (int j = 0; j < fileCount; j++) {
                    int inputSize = *(int *) memPtr;
                    void *memStartPtr = memPtr;
                    if (k < inputSize) {
                        inputSize = k;
                    }
                    for (int t = 0; t < inputSize; t++) {
                        memNode tempNode = *(memNode *) memPtr;
                        insertWord(&parentList, tempNode.word, tempNode.count);
                    }
                    memPtr = memStartPtr;
                    memPtr += WORD_SIZE;    // shouldn't it be ( WORD_SIZE * j )
                }
                if (shm_unlink(S_NAME) == -1) {
                    printf("Error removing %s\n", S_NAME);
                    exit(-1);
                }

                // Print Parent list
                if (fileCount > 0) {
                    writeFile(argv[2], parentList, k);
                } else {
                    // Create empty file
                    writeFile(argv[2], NULL, k);
                }

                // Deallocate parent list
                deallocList(parentList);

                // Deallocate input file name list
                free(inFileNames);
            }
        }

        else if( pids[i] < 0 ){
            // error
            printf( "ERROR: Could not perform fork()!\n" );
        }
    }
    return 0;
}


int create_tree( int k ){

    int pids[k];

    for( int i = 0; i < k; i++ ){

        pids[i] = fork();

        if( pids[i] == 0 ){
            // child
            printf( "CHILD | i: %d, child pid: %d, my pid: %d\n", i, pids[i], getpid() );
            exit(0);
        }

        else if( pids[i] > 0 ){
            // parent
            if( k == i + 1 ) {
                while( wait(NULL) > 0 );
                printf( "PARENT | i: %d, child pid: %d, my pid: %d\n", i, pids[i], getpid() );
            }
        }

        else if( pids[i] < 0 ){
            // error
            printf( "ERROR!\n" );
        }

    }

}





