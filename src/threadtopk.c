/*
 * CS342 OPERATING SYSTEMS PROJECT 1
 * Authors: Mert Ünlü & Barış Tan Ünal
 * Date: 21.03.2023
*/

#include <pthread.h>
#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "linkedlist.h"


//global variables
char** inputFiles;
struct Node** list;     //list for threads, that holds head pointers.
int wordNumber;         //number of words that should be found depending on the K argument.


//to store the index of the new thread which is created.
struct arg {
    int t_index;    //index of thread
};


//function for threads, this function is executed by all the treads that are created.
static void* do_task(void* arg_ptr) {

    FILE* inputFile;
    char word[64];          //max word length is 64.

    struct Node* tmpList;
    tmpList = NULL;

    inputFile = fopen(inputFiles[((struct arg *) arg_ptr)->t_index], "r");

    //check for the NULL case.
    if (inputFile == NULL)
        printf("Cannot open the file: %s \n", inputFiles[((struct arg *) arg_ptr)->t_index]);
    else {
        while (fscanf(inputFile, "%s", word) != EOF) {
            //Convert to scanned word to upper case.
            char* ptr = word;

            while (*ptr) {
                *ptr = toupper((unsigned char) *ptr);
                ptr++;
            }

            insertWord(&tmpList, word, 1);
        }
        fclose(inputFile);
    }
    list[((struct arg *) arg_ptr)->t_index] = tmpList;


    pthread_exit(NULL);


}


/*
int main(int argc, char *argv[]) {

    int count;                  // number of threads
    int result;

    int desiredK;               // desired number of top words from the arguments.
    char* resultMessage;


    if (argc < 5 && (argc < 4 && atoi(argv[3]) != 0)) {
        printf("usage: threadtopk <K> <outfile> <N> <infile1> .... <infileN>\n");
        exit(1);
    }


    count = atoi(argv[3]);    // amount of threads to be created.

    if (count != (argc - 4)) {
        printf("There must be %d input files", count);
        exit(1);
    }

    // Putting input files into global list
    inputFiles = malloc(sizeof(char *) * count);
    if (!inputFiles) { // If list == 0 after the call to malloc, allocation failed for some reason
        perror("Error allocating memory");
        abort();
    }
    for (int i = 0; i < count; ++i) {
        inputFiles[i] = argv[4 + i];
    }


    pthread_t tids[count];          // id of the threads
    struct arg t_args[count];       // thread function arguments
    desiredK = atoi(argv[1]);       // amount of top numbers

    list = malloc(sizeof(struct Node *) * count);
    if (!list) { // If list == 0 after the call to malloc, allocation failed for some reason
        perror("Error allocating memory");
        abort();
    }


    for (int i = 0; i < count; ++i) {

        t_args[i].t_index = i;
        result = pthread_create(&(tids[i]), NULL, do_task, (void *) &(t_args[i]));

        if (result != 0) {
            printf("thread create failed \n");
            exit(1);
        }
    }

    // printf("main: waiting all threads to terminate\n");
    for (int i = 0; i < count; ++i) {
        result = pthread_join(tids[i], (void **) &resultMessage);
        if (result != 0) {
            printf("thread join failed \n");
            exit(1);
        }
        //printf("thread terminated, msg = %s\n", retmsg);
        // we got the reason as the string pointed by retmsg.
        // space for that was allocated in thread function.
        // now we are freeing the allocated space.
        free(resultMessage);
    }

    //printf("main: all threads terminated\n");


    if (count > 0) {

        // Parent process will use the linked list of the first thread
        struct Node *parentList;
        parentList = list[0];
        for (int i = 1; i < count; ++i) {
            struct Node *temp = list[i];
            while (temp != NULL) {
                insertWord(&parentList, temp->word, temp->count);
                temp = temp->next;
            }
        }
        writeFile(argv[2], parentList, desiredK);
    } else {
        // Create empty file
        writeFile(argv[2], NULL, desiredK);
    }

    // deallocate input files list.
    free(inputFiles);


    // deallocate the lists.
    for (int i = 0; i < count; ++i) {
        deallocList(list[i]);
    }
    free(list);

    return 0;
}

*/
