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

#include "linkedlist.h"

#define S_NAME "shmname"
#define MAX_WORD_LENGTH 64        // max length of a word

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
/*
char** inFileNames;

int main(int argc, char *argv[]) {

    // 1. Get the number of words to find and number of input files from the arguments.
    int k = atoi( argv[1] );            // # of words to find,     where: 1 <= k <= 1000
    int fileCount = atoi( argv[3] );    // # of input files,       where: 1 <= N <= 10

    const int WORD_SIZE = sizeof(int) + ( k * sizeof(struct Node*) );
    const int TOTAL_SIZE = WORD_SIZE * fileCount;

    struct Node* childList = NULL;
    struct Node* parentList = NULL;

    // 2. Allocate memory for global file name array.
    inFileNames = malloc(sizeof(char *) * fileCount);

    if ( inFileNames == 0 ) { // allocation failed
        perror("ERROR: Memory could not be allocated!");
        abort();
    }

    for (int i = 0; i < fileCount; ++i) {
        inFileNames[ i ] = argv[ i + 4 ];
    }
    int shm_fd;
    shm_fd = shm_open(S_NAME, O_CREAT | O_RDWR, 0666);

    void *ptr;

    ftruncate(shm_fd, TOTAL_SIZE);


    // 3. Create "fileCount" number of child processes with fork().
    int pids[fileCount];

    for( int i = 0; i < fileCount; i++ ){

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
*/




