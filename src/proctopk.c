/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 14.03.2023
*/

#include <stdio.h>
#include <unistd.h>

int main(){

    //create process with pid.
    int pid;
    pid = fork();
    if( pid > 0 ){
        // parent
        printf( "parent: %d benim pid: %d\n", pid, getpid() );
    }
    else if( pid == 0 ){
        // child
        printf( "child: %d benim pid: %d\n", pid, getpid() );
    }
    else if( pid < 0 ){
        // error
    }

};