/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   init_var.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: jingyandong <jingyandong@student.codam.      +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/09/25 16:51:41 by jingyandong   #+#    #+#                 */
/*   Updated: 2025/09/28 18:34:25 by jdong         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "pipex.h"
#include <stdlib.h>

t_var	*initialize_var(int argc, char **envp)
{
	int		i;
	t_var	*var;

	i = 0;
	var = malloc(sizeof(t_var) + sizeof(t_cmd) * (argc - 3));
	if (!var)
		ft_error_malloc(var, "initialization\n");
	var->count = argc - 3;
	var->infd = -1;
	var->outfd = -1;
	var->exit = 0;
	while (i < var->count)
	{
		var->cmds[i].cmd = NULL;
		var->cmds[i].path = NULL;
		i++;
	}
	var->env_path = create_env_path(envp);
	if (!var->env_path)
		ft_error_malloc(var, "creating env path\n");
	return (var);
}

static void	append_slash(char **env_path)
{
	int		i;
	char	*tmp;

	i = 0;
	tmp = NULL;
	while (env_path[i])
	{
		tmp = ft_strjoin(env_path[i], "/");
		if (!tmp)
		{
			free_2d_arr(env_path);
			env_path = NULL;
			return ;
		}
		free(env_path[i]);
		env_path[i] = tmp;
		tmp = NULL;
		i++;
	}
}

/* Get PATH from enviroment and append / add the end */
void	*create_env_path(char **envp)
{
	int		i;
	char	**env_path;

	i = 0;
	env_path = NULL;
	while (envp[i] != NULL)
	{
		if (ft_strncmp("PATH=", envp[i], 5) == 0)
		{
			env_path = ft_split(envp[i] + 5, ':');
			if (!env_path)
				return (NULL);
			append_slash(env_path);
			break ;
		}
		i++;
	}
	if (envp[0] == NULL || env_path == NULL)
	{
		env_path = malloc(sizeof (char *) * 1);
		if (!env_path)
			return (NULL);
		env_path[0] = NULL;
	}
	return (env_path);
}
