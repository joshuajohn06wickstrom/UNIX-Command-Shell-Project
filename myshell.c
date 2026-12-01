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

        /* in the event no prompt is entered */
        if (n == 0){
            continue;
        }

        /* Printing Each Word(temp check) */
        for( int i = 0; i < n; i++){
            printf("args[%d] = %s\n", i, args[i])
        }
        
        /* Exit */
        if (strcmp(args[0], "exit") == 0){
            break;
        }

        /* cd */
        if (strcmp(args[0], "cd") == 0){
            const char *dir = args[1];

            if (dir == NULL){ //if no folder name specified, we return to the home directory location
                dir = getenv("HOME");
            }
            if (dir == NULL){
                fprintf(stderr, "cd: no directory given\n");
            }
            else if (chdir(dir) != 0){
                perror("cd");
            }
            continue;
        }
        
        /* fork, pid, exec */
        pid_t pid = fork();

        if (pid < 0){
            perror("fork");
            continue;
        }

        if (pid == 0){
            //child
            execvp(args[0], args);
            perror(args[0]); //only if exec failed
            _exit(1);
        }

        /* parent waits for child to finish before next prompt */
        waitpid(pid, NULL, 0);

    }
    return 0;
}