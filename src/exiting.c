/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   exiting.c                                          :+:    :+:            */
/*                                                     +:+                    */
/*   By: jingyandong <jingyandong@student.codam.      +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/09/10 17:53:22 by jingyandong   #+#    #+#                 */
/*   Updated: 2025/10/01 16:48:20 by jdong         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "pipex.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

void	ft_error_failure(t_var *var, char *str, int **pipes, int n)
{
	ft_error_printing(str);
	free_pipes(pipes, n);
	free_var(var);
	exit(EXIT_FAILURE);
}

/* used anywhere that malloc is failed*/
void	ft_error_malloc(t_var *var, char *mes)
{
	if (var)
	{
		if (var->infd != -1)
			close(var->infd);
		if (var->outfd != -1)
			close(var->outfd);
		free_var(var);
	}
	ft_putstr_fd("Fail to malloc at ", 2);
	ft_putstr_fd(mes, 2);
	exit(EXIT_FAILURE);
}

void	ft_free_exit(int **pipes, t_var *var, int code)
{
	int	n;

	n = var->count - 1;
	if (var)
		free_var(var);
	free_pipes(pipes, n);
	exit(code);
}

void	ft_error_printing(char *mes)
{
	ft_putstr_fd("sh: ", 2);
	ft_putstr_fd(mes, 2);
	write(2, ": ", 2);
	ft_putstr_fd(strerror(errno), 2);
	write(2, "\n", 1);
}
