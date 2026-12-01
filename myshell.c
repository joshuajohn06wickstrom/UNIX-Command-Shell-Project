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
        /* Splitting into words/commands */
        int n = 0;
        char *tok = strtok(line, " \t");
        while (tok != NULL && n < MAX_ARGS - 1){
            args[n++] = tok;
            tok = strtok(NULL, " \t");
        }
        args[n] = NULL;
        
        


    }
}