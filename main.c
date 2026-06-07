#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

void parse_input(char *input, char **args)
{
    int index = 0;

    char *token = strtok(input, " \t\n");

    while (token != NULL && index < MAX_ARGS - 1)
    {
        args[index] = token;
        index++;
        token = strtok(NULL, " \t\n");
    }

    args[index] = NULL;
}

void execute_command(char **args)
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        return;
    }

    if (pid == 0)
    {
        if (execvp(args[0], args) == -1)
        {
            perror("command failed");
        }

        exit(EXIT_FAILURE);
    }
    else
    {
        int status;
        waitpid(pid, &status, 0);
    }
}

int main()
{
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    while (1)
    {
        printf("mini-shell> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\n");
            break;
        }
        parse_input(input, args);

        if(args[0] == NULL)
        {
            continue;
        }
        if (strcmp(args[0], "exit") == 0)
        {
            printf("Exiting mini shell...\n");
            break;
        }
            if (strcmp(args[0], "cd") == 0)
        {
            if (args[1] == NULL)
            {
                fprintf(stderr, "cd: missing directory\n");
            }
            else if (chdir(args[1]) != 0)
            {
                perror("cd failed");
            }

            continue;
        }

        if (strcmp(args[0], "pwd") == 0)
        {
            char cwd[1024];

            if (getcwd(cwd, sizeof(cwd)) != NULL)
            {
                printf("%s\n", cwd);
            }
            else
            {
                perror("pwd failed");
            }

            continue;
        }

        execute_command(args);
  
    }
    return 0;

}