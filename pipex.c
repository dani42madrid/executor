/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danielm3 <danielm3@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 11:27:24 by danielm3          #+#    #+#             */
/*   Updated: 2025/08/27 13:17:09 by danielm3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

/* Set up child to read from infile and write to the pipe */
/* Then execute the command with redirected stdio */
void	writing_child(char **argv, char **envp, int pipe_fd[2])
{
	int	in_fd;

	close(pipe_fd[0]);
	in_fd = open_file(argv[1], 0);
	if (dup2(in_fd, STDIN_FILENO) < 0
		|| dup2(pipe_fd[1], STDOUT_FILENO) < 0)
	{
		close(in_fd);
		pipe_error_exit(pipe_fd);
	}
	close(pipe_fd[1]);
	close(in_fd);
	exec_cmd(argv[2], envp);
}

/* Set up child to read from the pipe and write to outfile */
/* Then execute the command with redirected stdio */
void	reading_child(char **argv, char **envp, int pipe_fd[2])
{
	int	out_fd;

	close(pipe_fd[1]);
	out_fd = open_file(argv[4], 1);
	if (dup2(pipe_fd[0], STDIN_FILENO) < 0
		|| dup2(out_fd, STDOUT_FILENO) < 0)
	{
		close(out_fd);
		pipe_error_exit(pipe_fd);
	}
	close(pipe_fd[0]);
	close(out_fd);
	exec_cmd(argv[3], envp);
}


void	allocate_pipes(int n_commands, )
{
	
}

/* Create a pipe and fork two children for the pipeline */
/* Parent closes pipe FDs and waits for both children */
void	run_pipex(int n_commands, char **argv, char **envp)
{
	t_pipe	*pipe_array;
	pid_t	pid1;
	pid_t	pid2;
	int		status;

	
	if (pipe(pipe_fd) < 0)
		exit(EXIT_FAILURE);
	pid1 = fork();
	if (pid1 < 0)
		pipe_error_exit(pipe_fd);
	if (pid1 == 0)
		writing_child(argv, envp, pipe_fd);
	pid2 = fork();
	if (pid2 < 0)
		pipe_error_exit(pipe_fd);
	if (pid2 == 0)
		reading_child(argv, envp, pipe_fd);
	close_pipe_fd(pipe_fd);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);
	if (WIFEXITED(status))
		exit(WEXITSTATUS(status));
	else
		exit(EXIT_FAILURE);
}

/* Detects leading spaces in cmd, prints error and exits with status 127 */
/* Extracts the commmand name without spaces for the error message */
void	cmd_leading_spaces_check(char *cmd)
{
	int		i;
	char	*name;

	i = 0;
	if (cmd[0] == ' ' || cmd[0] == '\t')
	{
		while (cmd[i] && (cmd[i] == ' ' || cmd[i] == '\t'))
			i++;
		while (cmd[i] && cmd[i] != ' ' && cmd[i] != '\t')
			i++;
		name = ft_substr(cmd, 0, i);
		ft_putstr_fd("pipex: ", 2);
		ft_putstr_fd(name, 2);
		ft_putendl_fd(": command not found", 2);
		free(name);
		exit(127);
	}
}

/* Entry point: checks args and starts the pipeline */
int	main(int argc, char **argv, char **envp)
{
	int	n_commands;
	
	n_commands = 0;
	if (argc < 4)
	{
		ft_putstr_fd("Usage: ./pipex infile n_commands outfile\n", 2);
		ft_putstr_fd("1 input file, 1 output file and at least 1 command\n", 2);
		exit(EXIT_FAILURE);
	}
	n_commands = argc - 3;
	run_pipex(n_commands, argv, envp);
	return (0);
}
