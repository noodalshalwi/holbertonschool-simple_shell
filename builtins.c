#include "shell.h"
#include <string.h>

/**
 * match_builtin - checks if input matches a built-in command
 * @line: input command
 * @command: built-in command name
 *
 * Return: 1 if matched, otherwise 0
 */
static int match_builtin(const char *line, const char *command)
{
	size_t len;

	while (*line == ' ' || *line == '\t')
		line++;

	len = strlen(command);
	if (strncmp(line, command, len) != 0)
		return (0);

	line += len;
	while (*line == ' ' || *line == '\t')
		line++;

	return (*line == '\0');
}

/**
 * handle_builtin - handles exit and env commands
 * @line: input command
 * @env: environment variables
 * @status: pointer to shell exit status
 *
 * Return: 2 for exit, 1 for env, 0 if not a built-in
 */
int handle_builtin(char *line, char **env, int *status)
{
	int i;

	if (match_builtin(line, "exit"))
		return (2);

	if (!match_builtin(line, "env"))
		return (0);

	for (i = 0; env != NULL && env[i] != NULL; i++)
	{
		if (printf("%s\n", env[i]) < 0)
		{
			*status = 1;
			return (1);
		}
	}

	*status = 0;
	return (1);
}
