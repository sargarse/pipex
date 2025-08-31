/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgarcia3 <sgarcia3@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 23:58:42 by sgarcia3          #+#    #+#             */
/*   Updated: 2025/08/18 23:58:48 by sgarcia3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <fcntl.h>  // fork, execve, pipe, dup2, access, read, write, close
# include <stdio.h>  // open
# include <stdlib.h> // malloc, free, exit
# include <string.h>
# include <sys/wait.h> // wait, waitpid
# include <unistd.h>   // perror
# include <errno.h>
# include "libft/libft.h"

typedef struct s_pipex
{
	int		infile;
	int		outfile;
	char	*cmd1;
	char	*cmd2;
	int		pipefd[2];
	pid_t	pid1;
	pid_t	pid2;
	char	**envp;
}			t_pipex;

void		error_exit(char *str);
void		die_cmd_not_found(char *cmd);
void		die_execve_error(void);
char		*get_command_path(char *cmd, char **envp);
void		execute_command(char *cmd, char **envp);
void		close_pipes(t_pipex *px);
char		**get_path_array(char **envp);
char		*try_path(char *cmd, char *path);
void		init_pipex(t_pipex *pipex, int argc, char **argv, char **envp);
void		cleanup_pipex(t_pipex *pipex);
void		first_child(int *pipe_fd, t_pipex *pipex, char **envp);
void		second_child(int *pipe_fd, t_pipex *pipex, char **envp);
void		ft_free_split(char **split);

#endif
