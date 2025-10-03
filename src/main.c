/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: jingyandong <jingyandong@student.codam.      +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/09/10 17:13:59 by jingyandong   #+#    #+#                 */
/*   Updated: 2025/09/28 16:29:38 by jdong         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "pipex.h"
#include <stdlib.h>
#include <unistd.h>

int	main(int argc, char **argv, char **envp)
{
	t_var	*var;

	if (argc != 5)
	{
		ft_putstr_fd("Enter as following formats\n"
			"./pipex infile \"ls -l\" \"wc -l\" outfile\n", 2);
		return (EXIT_SUCCESS);
	}
	var = initialize_var(argc, envp);
	open_files(var, argv);
	parse_commands(var, argv);
	pipe_command(var);
	return (EXIT_SUCCESS);
}
