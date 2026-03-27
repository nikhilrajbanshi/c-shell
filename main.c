#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    char input[50];
    char *path = getenv("PATH");
    while(1){
    printf(">> ");
    scanf("%49s", input);
        if(strcmp(input,"exit")==0){
            break;
        }
    
    if (!path) {
        fprintf(stderr, "PATH not found\n");
        return EXIT_FAILURE;
    }

    char *path_copy = strdup(path);
    char *dir = strtok(path_copy, ":");
    int found = 0;

    while (dir != NULL) {
        char file_path[256];
        snprintf(file_path, sizeof(file_path), "%s/%s", dir, input);

    
        if (access(file_path, X_OK) == 0) {
            pid_t pid = fork();

            if (pid == 0) { 
                char *args[] = {file_path, NULL};
                execv(file_path, args);
                perror("Exec failed"); 
                exit(EXIT_FAILURE);
            } else if (pid > 0) { 
                wait(NULL);
            } else {
                perror("Fork failed");
                free(path_copy);
                return EXIT_FAILURE;
            }

            found = 1;
            break;
        }

        dir = strtok(NULL, ":");
    }

    if (!found) {
       printf("Command not found\n");
    }

    free(path_copy);
}
    return 0;
}

