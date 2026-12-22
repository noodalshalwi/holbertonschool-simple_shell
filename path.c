#include "shell.h"
#include <string.h>

/**
 * get_env_path - finds PATH in the environment
 * @env: environment variables
 *
 * Return: PATH value, or NULL
 */
static const char *get_env_path(char **env)
{
	int i;

	for (i = 0; env != NULL && env[i] != NULL; i++)
	{
		if (strncmp(env[i], "PATH=", 5) == 0)
			return (env[i] + 5);
	}

	return (NULL);
}

/**
 * make_candidate - builds a possible executable path
 * @dir: directory
 * @len: directory length
 * @command: command name
 *
 * Return: allocated path, or NULL
 */
static char *make_candidate(const char *dir, size_t len,
	const char *command)
{
	char *full;
	size_t cmd_len = strlen(command);

	full = malloc(len + cmd_len + 3);
	if (full == NULL)
		return (NULL);

	if (len == 0)
	{
		full[0] = '.';
		full[1] = '/';
		memcpy(full + 2, command, cmd_len + 1);
	}
	else
	{
		memcpy(full, dir, len);
		full[len] = '/';
		memcpy(full + len + 1, command, cmd_len + 1);
	}

	return (full);
}

/**
 * search_path - searches directories for a command
 * @path: PATH environment value
 * @command: command name
 *
 * Return: allocated executable path, or NULL
 */
static char *search_path(const char *path, const char *command)
{
	const char *start = path, *end;
	char *full;
	size_t len;

	while (1)
	{
		end = strchr(start, ':');
		len = end ? (size_t)(end - start) : strlen(start);
		full = make_candidate(start, len, command);
		if (full == NULL)
			return (NULL);
		if (access(full, X_OK) == 0)
			return (full);
		free(full);
		if (end == NULL)
			break;
		start = end + 1;
	}

	return (NULL);
}

/**
 * find_command - finds a command using PATH
 * @command: command name
 * @env: environment variables
 *
 * Return: allocated executable path, or NULL
 */
char *find_command(char *command, char **env)
{
	const char *path;

	if (command == NULL || *command == '\0')
		return (NULL);

	if (strchr(command, '/') != NULL)
	{
		if (access(command, X_OK) == 0)
			return (strdup(command));
		return (NULL);
	}

	path = get_env_path(env);
	if (path == NULL)
		return (NULL);

	return (search_path(path, command));
}
