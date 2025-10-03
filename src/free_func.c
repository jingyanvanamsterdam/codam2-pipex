/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   helper_func.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: jingyandong <jingyandong@student.codam.      +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/09/18 16:06:41 by jingyandong   #+#    #+#                 */
/*   Updated: 2025/09/23 11:55:16 by jingyandong   ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "pipex.h"

void	free_2d_arr(char **arr)
{
	int	i;

	i = 0;
	while (arr[i] != NULL)
	{
		free(arr[i]);
		arr[i] = NULL;
		i++;
	}
	free(arr);
}

void	free_cmds(t_cmd cmd)
{
	if (cmd.cmd)
	{
		free_2d_arr(cmd.cmd);
		cmd.cmd = NULL;
	}
	if (cmd.path)
	{
		free(cmd.path);
		cmd.path = NULL;
	}
}

void	free_var(t_var *var)
{
	int	i;

	i = 0;
	if (var->env_path)
	{
		free_2d_arr(var->env_path);
		var->env_path = NULL;
	}
	while (i < var->count)
	{
		free_cmds(var->cmds[i]);
		i++;
	}
	free(var);
}

void	free_pipes(int **pipes, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		free(pipes[i]);
		pipes[i] = NULL;
		i++;
	}
	free(pipes);
	pipes = NULL;
}
