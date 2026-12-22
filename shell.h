#ifndef SHELL_H
#define SHELL_H

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int execute_command(char *command, char *program, char **env, int line);

char *find_command(char *command, char **env);
int handle_builtin(char *line, char **env, int *status);
#endif
