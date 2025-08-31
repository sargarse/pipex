/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgarcia3 <sgarcia3@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 23:53:54 by sgarcia3          #+#    #+#             */
/*   Updated: 2025/08/18 23:53:57 by sgarcia3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	cleanup_pipex(t_pipex *pipex)
{
	if (pipex->infile >= 0)
		close(pipex->infile);
	if (pipex->outfile >= 0)
		close(pipex->outfile);
}

void	init_pipex(t_pipex *pipex, int argc, char **argv, char **envp)
{
	pipex->cmd1 = argv[2];
	pipex->cmd2 = argv[3];
	pipex->envp = envp;
	pipex->outfile = open(argv[argc - 1], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (pipex->outfile < 0)
		error_exit("Error opening output file");
	pipex->infile = open(argv[1], O_RDONLY);
	if (pipex->infile < 0)
	{
		perror("Error opening input file");
		pipex->infile = open("/dev/null", O_RDONLY);
		if (pipex->infile < 0)
			error_exit("Failed to open /dev/null");
	}
}

void	handle_error(char *message)
{
	perror(message);
	exit(EXIT_FAILURE);
}

void	check_args(int argc)
{
	if (argc != 5)
	{
		ft_putstr_fd("Error: Invalid number of arguments\n", 2);
		exit(EXIT_FAILURE);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_pipex	pipex;
	pid_t	pid1;
	pid_t	pid2;

	check_args(argc);
	init_pipex(&pipex, argc, argv, envp);
	if (pipe(pipex.pipefd) == -1)
		handle_error("Pipe");
	pid1 = fork();
	if (pid1 < 0)
		handle_error("Fork");
	if (pid1 == 0)
		first_child(pipex.pipefd, &pipex, envp);
	pid2 = fork();
	if (pid2 < 0)
		handle_error("Fork");
	if (pid2 == 0)
		second_child(pipex.pipefd, &pipex, envp);
	close_pipes(&pipex);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);
	cleanup_pipex(&pipex);
	return (0);
}
