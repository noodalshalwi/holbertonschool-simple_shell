#include "shell.h"
#include <string.h>

/**
 * parse_command - splits a command into arguments
 * @command: command line to split
 * @args: array to store arguments
 *
 * Return: number of arguments, or -1 on overflow
 */
static int parse_command(char *command, char **args)
{
	char *token;
	int i = 0;

	token = strtok(command, " \t");
	while (token != NULL && i < 63)
	{
		args[i++] = token;
		token = strtok(NULL, " \t");
	}
	args[i] = NULL;

	if (token != NULL)
		return (-1);

	return (i);
}

/**
 * run_program - executes a program in a child process
 * @path: allocated executable path
 * @args: command arguments
 * @program: shell program name
 * @env: environment variables
 *
 * Return: exit status
 */
static int run_program(char *path, char **args,
	char *program, char **env)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(program);
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, env);
		perror(program);
		free(path);
		_exit(126);
	}

	free(path);
	if (waitpid(pid, &status, 0) == -1)
		return (1);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));

	return (1);
}

/**
 * execute_command - executes a command with arguments
 * @command: command line
 * @program: shell program name
 * @env: environment variables
 * @line: input line number
 *
 * Return: command exit status
 */
int execute_command(char *command, char *program, char **env, int line)
{
	char *args[64], *path;
	int count;

	count = parse_command(command, args);
	if (count == -1)
		return (1);
	if (count == 0)
		return (0);

	path = find_command(args[0], env);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			program, line, args[0]);
		return (127);
	}

	return (run_program(path, args, program, env));
}
