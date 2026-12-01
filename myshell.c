#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE_SIZE 1024
#define MAX_ARGS 64

int main(void){
    char line[MAX_LINE_SIZE];
    char *args{MAX_ARGS};

    while (1){
        /* Text Prompt For The User */
        printf("WarkShell>");
        fflush(stdout);
        /* Reading The Prompt */
        if (fgets(line, sizeof(line), stdin) == NULL){
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        


    }
}