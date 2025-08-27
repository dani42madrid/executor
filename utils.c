/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danielm3 <danielm3@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/27 11:53:14 by danielm3          #+#    #+#             */
/*   Updated: 2025/05/18 17:08:26 by danielm3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

/* Opens a file on read or write mode. If the file does not exist, it will */
/* create it and if it does exist, it will truncate it. */
int	open_file(char *path, int mode)
{
	int	fd;

	if (mode == 0)
		fd = open(path, O_RDONLY);
	else
		fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		ft_putstr_fd("pipex: ", 2);
		perror(path);
		exit(EXIT_FAILURE);
	}
	return (fd);
}

/* Frees a NULL-terminated array of strings. */
void	free_str_array(char **str_array)
{
	size_t	i;

	if (!str_array)
		return ;
	i = 0;
	while (str_array[i])
		free(str_array[i++]);
	free(str_array);
}

/* Splits the command string, resolves its executable path, and executes */
/* it. On failure, prints an error message, frees the argument array, */
/* and exits. */
void	exec_cmd(char *cmd, char **envp)
{
	char	**args;
	char	*full_path;

	if (*cmd == '\0')
		exit((ft_putendl_fd("pipex: \'\': command not found", 2), 127));
	cmd_leading_spaces_check(cmd);
	args = split_command(cmd);
	if (access(args[0], X_OK) == 0)
		full_path = ft_strdup(args[0]);
	else
		full_path = get_path(args[0], envp);
	if (!full_path)
		cmd_not_found(args[0], args, envp);
	execve(full_path, args, envp);
	perror("pipex");
	free(full_path);
	free_str_array(args);
	exit(EXIT_FAILURE);
}

/* Extracts and returns the value of the given environment variable. */
char	*extract_env_value(char *name, char **envp)
{
	int		i;
	int		j;
	char	*env_var_name;

	i = 0;
	while (envp[i])
	{
		j = 0;
		while (envp[i][j] && envp[i][j] != '=')
			j++;
		env_var_name = ft_substr(envp[i], 0, j);
		if (ft_strncmp(env_var_name, name, j) == 0)
		{
			free(env_var_name);
			return (envp[i] + j + 1);
		}
		free(env_var_name);
		i++;
	}
	return (NULL);
}

/* Searches PATH for cmd, returns the full executable path 
or cmd if not found. */
char	*get_path(char *cmd, char **envp)
{
	char	**dirs;
	char	*path_str;
	char	*dir_path;
	char	*cmd_path;
	int		i;

	path_str = extract_env_value("PATH", envp);
	dirs = ft_split(path_str, ':');
	if (!path_str || !dirs)
		return (NULL);
	i = 0;
	while (dirs[i])
	{
		dir_path = ft_strjoin(dirs[i], "/");
		cmd_path = ft_strjoin(dir_path, cmd);
		free(dir_path);
		if (access(cmd_path, X_OK) == 0)
		{
			free_str_array(dirs);
			return (cmd_path);
		}
		free(cmd_path);
		i++;
	}
	return (free_str_array(dirs), NULL);
}
