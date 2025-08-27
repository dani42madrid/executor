/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danielm3 <danielm3@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/10 18:44:19 by danielm3          #+#    #+#             */
/*   Updated: 2025/08/27 13:17:23 by danielm3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "libft/libft.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_pipe
{
	int	pipe;
	int	pipe_fd[2];
} t_pipe;

void		writing_child(char **argv, char **envp, int pipe_fd[2]);
void		reading_child(char **argv, char **envp, int pipe_fd[2]);
void		run_pipex(int n_commands, char **argv, char **envp);
void		cmd_leading_spaces_check(char *cmd);

char		**split_command(char *cmd);

int			open_file(char *path, int mode);
void		free_str_array(char **str_array);
void		exec_cmd(char *cmd, char **envp);
char		*extract_env_value(char *name, char **envp);
char		*get_path(char *cmd, char **envp);

void		close_pipe_fd(int *pipe_array);
void		pipe_error_exit(int *pipe_array);
void		cmd_not_found(char *cmd, char **args, char **envp);

#endif