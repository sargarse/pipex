/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgarcia3 <sgarcia3@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 23:45:22 by sgarcia3          #+#    #+#             */
/*   Updated: 2025/08/18 23:46:23 by sgarcia3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	exec_with_shell_fallback(char *cmd_path, char *const argv[],
								char *const envp[])
{
	int		argc;
	char	**sh_argv;
	int		i;

	argc = 0;
	while (argv[argc])
		argc++;
	sh_argv = (char **)malloc(sizeof(char *) * (argc + 2));
	if (!sh_argv)
		return (-1);
	sh_argv[0] = (char *)"sh";
	sh_argv[1] = cmd_path;
	i = 1;
	while (i < argc)
	{
		sh_argv[i + 1] = (char *)argv[i];
		i++;
	}
	sh_argv[argc + 1] = NULL;
	execve("/bin/sh", (char *const *)sh_argv, (char *const *)envp);
	free(sh_argv);
	return (-1);
}

char	*get_command_path(char *cmd, char **envp)
{
	char	**paths;
	char	*path;
	int		i;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	paths = get_path_array(envp);
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		path = try_path(cmd, paths[i]);
		if (path)
		{
			ft_free_split(paths);
			return (path);
		}
		i++;
	}
	ft_free_split(paths);
	return (NULL);
}

void	execute_command(char *cmd, char **envp)
{
	char	**args;
	char	*cmd_path;

	args = ft_split(cmd, ' ');
	if (!args || !args[0])
	{
		ft_free_split(args);
		error_exit("Invalid command");
	}
	cmd_path = get_command_path(args[0], envp);
	if (!cmd_path)
		die_cmd_not_found(args[0]);
	free(args[0]);
	args[0] = cmd_path;
	execve(cmd_path, args, envp);
	if (errno == ENOEXEC)
		exec_with_shell_fallback(cmd_path, (char *const *)args,
			(char *const *)envp);
	ft_free_split(args);
	error_exit("Execve failed");
}
