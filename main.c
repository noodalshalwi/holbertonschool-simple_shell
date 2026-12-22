#include "shell.h"

/**
 * main - runs the simple shell
 * @argc: argument count
 * @argv: argument values
 * @envp: environment variables
 *
 * Return: last command exit status
 */
int main(int argc, char **argv, char **envp)
{
	char *line = NULL;
	size_t size = 0;
	ssize_t nread;
	int number = 0, status = 0, builtin;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		nread = getline(&line, &size, stdin);
		if (nread == -1)
			break;

		number++;
		if (nread > 0 && line[nread - 1] == '\n')
			line[nread - 1] = '\0';

		builtin = handle_builtin(line, envp, &status);
		if (builtin == 2)
			break;

		if (builtin == 0 && line[0] != '\0')
			status = execute_command(line, argv[0], envp, number);
	}

	free(line);
	return (status);
}
