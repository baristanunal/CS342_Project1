/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 14.03.2023
*/

#include <stdio.h>
#include <unistd.h>

int main(){

    int pid;
    pid = fork();
    if( pid > 0 ){
        // child
    }
    else if( pid == 0 ){
        // parent
    }
    else if( pid < 0 ){
        // error
    }

};