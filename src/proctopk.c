/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 14.03.2023
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int create_tree( int pid, int k ){

    if( pid > 0 ){

        int pids[ k ];

        // parent
        for( int i = 0; i < k; i++ ){

            pids[ i ] = fork();
            printf( "parent: %d benim pid: %d\n", pids[i], getpid() );
        }

    }
    else if( pid == 0 ){
        // left child
        printf( "child: %d benim pid: %d\n", pid, getpid() );
    }
    else if( pid < 0 ){
        // error
    }

}

int main(){

    int k = 10;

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





};