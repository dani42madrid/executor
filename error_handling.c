/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danielm3 <danielm3@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 12:24:34 by danielm3          #+#    #+#             */
/*   Updated: 2025/05/19 11:36:38 by danielm3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

/* Closes both ends of the pipe after child processes have finished */
void	close_pipe_fd(int *pipe_array)
{
	close(pipe_array[0]);
	close(pipe_array[1]);
}

/* Closes the pipe and exits if a dup operation fails */
void	pipe_error_exit(int *pipe_array)
{
	close_pipe_fd(pipe_array);
	exit(EXIT_FAILURE);
}

/* Prtints with write the correct message whether the path is unset or not */
void	cmd_not_found(char *cmd, char **args, char **envp)
{
	char	*p1;
	char	*suffix;
	char	*msg;
	size_t	len;
	char	*path_str;

	path_str = extract_env_value("PATH", envp);
	p1 = ft_strjoin("pipex: ", cmd);
	if (!path_str)
		suffix = ft_strdup(": No such file or directory\n");
	else
		suffix = ft_strdup(": command not found\n");
	msg = ft_strjoin(p1, suffix);
	len = ft_strlen(msg);
	write(2, msg, len);
	free(p1);
	free(suffix);
	free(msg);
	free_str_array(args);
	exit(127);
}
