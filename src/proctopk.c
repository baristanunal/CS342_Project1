/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 14.03.2023
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){

    int pid1;
    pid1 = fork();

    if( pid1 > 0 ){

        int pid2;
        pid2 = fork();

        if( pid2 > 0 ){
            // parent
            wait(NULL);
            printf( "parent: %d benim pid: %d\n", pid2, getpid() );
        }
        else if( pid2 == 0 ){
            // right child
            printf( "right child: %d benim pid: %d\n", pid2, getpid() );
        }
        else if( pid2 < 0 ){
            // error
        }

    }
    else if( pid1 == 0 ){
        // left child
        printf( "left child: %d benim pid: %d\n", pid1, getpid() );
    }
    else if( pid1 < 0 ){
        // error
    }

};