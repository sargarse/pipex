/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgarcia3 <sgarcia3@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 23:53:54 by sgarcia3          #+#    #+#             */
/*   Updated: 2025/08/18 23:53:57 by sgarcia3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	first_child(int *pipe_fd, t_pipex *pipex, char **envp)
{
	close(pipe_fd[0]);
	if (dup2(pipex->infile, STDIN_FILENO) == -1)
		error_exit("dup2");
	if (dup2(pipe_fd[1], STDOUT_FILENO) == -1)
		error_exit("dup2");
	close(pipe_fd[1]);
	if (pipex->infile >= 0 && pipex->infile != STDIN_FILENO)
		close(pipex->infile);
	if (pipex->outfile >= 0 && pipex->outfile != STDOUT_FILENO)
		close(pipex->outfile);
	execute_command(pipex->cmd1, envp);
	exit(127);
}

void	second_child(int *pipe_fd, t_pipex *pipex, char **envp)
{
	close(pipe_fd[1]);
	if (dup2(pipe_fd[0], STDIN_FILENO) == -1)
		error_exit("dup2");
	if (dup2(pipex->outfile, STDOUT_FILENO) == -1)
		error_exit("dup2");
	close(pipe_fd[0]);
	if (pipex->infile >= 0 && pipex->infile != STDIN_FILENO)
		close(pipex->infile);
	if (pipex->outfile >= 0 && pipex->outfile != STDOUT_FILENO)
		close(pipex->outfile);
	execute_command(pipex->cmd2, envp);
	exit(127);
}
