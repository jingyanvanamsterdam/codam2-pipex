/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   helper_func.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: jingyandong <jingyandong@student.codam.      +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/09/18 15:07:34 by jingyandong   #+#    #+#                 */
/*   Updated: 2025/10/03 14:18:56 by jdong         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "pipex.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* create fd for infile and outfile, if wrong, set exit code
*/
void	open_files(t_var *var, char **argv)
{
	int	outfile;

	outfile = (var->count) + 2;
	if (access(argv[1], F_OK) == -1 || access(argv[1], R_OK) == -1)
	{
		ft_error_printing(argv[1]);
		var->infd = open("/dev/null", O_RDONLY);
	}
	else
		var->infd = open(argv[1], O_RDONLY);
	if (access(argv[outfile], F_OK) == 0 && access(argv[outfile], W_OK) == -1)
		ft_error_printing(argv[outfile]);
	else
		var->outfd = open(argv[outfile], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (var->infd == -1 || var->outfd == -1)
		perror("open file");
}

/* Static func for parse command. malloc through strjoin*/
static char	*append_cmd_path(t_var *var, char *command)
{
	int		i;
	char	*tmp;

	i = 0;
	tmp = NULL;
	if (access(command, F_OK) == 0)
	{
		tmp = ft_strdup(command);
		if (!tmp)
			ft_error_malloc(var, "making command path\n");
		return (tmp);
	}
	if (var->env_path[0] == NULL)
		return (tmp);
	while (var->env_path[i])
	{
		tmp = ft_strjoin(var->env_path[i++], command);
		if (!tmp)
			ft_error_malloc(var, "making command path\n");
		if (access(tmp, F_OK) == 0)
			break ;
		free(tmp);
		tmp = NULL;
	}
	return (tmp);
}

/* Parse commands 
if commands is an empty string, do nothing, cmd remain as initialization NULL;
1. var->cmds[i].cmd: split each command by space;
2. var->cmds[i].path: append main command to the path, 
	if cmd can be accessed, create the path; otherwise path = NULL;
*/
void	parse_commands(t_var *var, char **argv)
{
	int		i;
	char	*command;

	i = 0;
	command = NULL;
	while (i < var->count)
	{
		while (*argv[i + 2] == ' ')
			argv[i + 2]++;
		if (*argv[i + 2] != '\0')
		{
			var->cmds[i].cmd = ft_split(argv[i + 2], ' ');
			if (!var->cmds[i].cmd)
				ft_error_malloc(var, "creating commands\n");
			command = var->cmds[i].cmd[0];
			var->cmds[i].path = append_cmd_path(var, command);
			if (!var->cmds[i].path)
				ft_error_printing(command);
		}
		i++;
	}
}

void	close_pipes(int **pipes, t_var *var, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
	if (var->infd != -1)
		close(var->infd);
	if (var->outfd != -1)
		close(var->outfd);
}

void	parent_close_file(t_var *var, int i, int **pipes)
{
	if (i != 0)
		close(pipes[i - 1][0]);
	else if (var->infd != -1)
		close(var->infd);
	if (i < var->count - 1)
		close(pipes[i][1]);
	else if (var->outfd != -1)
		close(var->outfd);
}
