/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 14.03.2023
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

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

int main(){

    int k = 10;
    create_tree( k );

    /*
    for( int i = 0; i < k; i++ ){

        int pid;
        pid = fork();

        if( pid == 0 ){
            // child
            printf( "CHILD | i: %d, child pid: %d, my pid: %d\n", i, pid, getpid() );
            exit(0);
        }

        else if( pid > 0 ){
            // parent
            if( k == i + 1 ) {
                while( wait(NULL) > 0 );
                printf( "PARENT | i: %d, child pid: %d, my pid: %d\n", i, pid, getpid() );
            }
        }

        else if( pid < 0 ){
            // error
        }

    }
     */





};