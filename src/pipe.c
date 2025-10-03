/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   pipe.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: jingyandong <jingyandong@student.codam.      +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/09/18 21:05:20 by jingyandong   #+#    #+#                 */
/*   Updated: 2025/10/01 16:42:08 by jdong         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>

extern char		**environ;

/*Each process
if path has problem and failed, it will call error command and free things. 
if it is failed because of command script, it would not going to this process, 
than it will close and free everything on its own. and print in stderr. */
int	dup_files(t_var *var, int *file, int **pipes, int i)
{
	if (i == 0)
		file[0] = var->infd;
	else
		file[0] = pipes[i - 1][0];
	if (i == (var->count) - 1)
		file[1] = var->outfd;
	else
		file[1] = pipes[i][1];
	if (var->infd != -1 && dup2(file[0], STDIN_FILENO) < 0)
		ft_error_printing("dup2 input fail");
	if (dup2(file[1], STDOUT_FILENO) < 0)
	{
		if (var->outfd != -1)
			ft_error_printing("dup2 output fail");
		var->exit = 1;
		close_pipes(pipes, var, (var->count - 1));
		return (var->exit);
	}
	close_pipes(pipes, var, (var->count - 1));
	return (var->exit);
}

void	execve_cmd(t_var *var, int i)
{
	if (!(var->cmds[i].cmd))
	{
		var->exit = 0;
		return ;
	}
	if (!var->cmds[i].path)
	{
		var->exit = EXIT_NOCMD;
		return ;
	}
	if (execve(var->cmds[i].path, var->cmds[i].cmd, environ) == -1)
	{
		ft_error_printing(var->cmds[i].cmd[0]);
		var->exit = EXIT_CMD_NOEXC;
	}
}

/* Return value:
if fork() failed, it will return -1, 
in the parent process, exit code will be 1.
otherwise, it will return the last pid, 
which will be used to get exit code of last cmd;
close every fd for the parent level too.
*/
int	create_process(t_var *var, int **pipes)
{
	int		i;
	int		file[2];
	pid_t	pid;
	int		code;

	i = 0;
	code = 0;
	while (i < var->count)
	{
		pid = fork();
		if (pid < 0)
			return (perror("sh: fork"), -1);
		else if (pid == 0)
		{
			if (dup_files(var, file, pipes, i) == 0)
				execve_cmd(var, i);
			code = var->exit;
			ft_free_exit(pipes, var, code);
		}
		else
			parent_close_file(var, i, pipes);
		i++;
	}
	return (pid);
}

int	**create_pipes(t_var *var)
{
	int	i;
	int	**pipes;

	i = 0;
	pipes = malloc(sizeof(int *) * (var->count - 1));
	if (!pipes)
		ft_error_malloc(var, "creating pipes\n");
	while (i < (var->count - 1))
	{
		pipes[i] = malloc(sizeof(int) * 2);
		if (!pipes[i] || pipe(pipes[i]) == -1)
		{
			close_pipes(pipes, var, i);
			if (var->infd != -1)
				close(var->infd);
			if (var->outfd != -1)
				close(var->outfd);
			ft_error_failure(var, "pipe: ", pipes, i);
		}
		i++;
	}
	return (pipes);
}

void	pipe_command(t_var *var)
{
	int	**pipes;
	int	pid;
	int	status;
	int	code;

	pipes = create_pipes(var);
	pid = create_process(var, pipes);
	code = 0;
	if (pid == -1)
	{
		close_pipes(pipes, var, (var->count - 1));
		code = 1;
	}
	else if (waitpid(pid, &status, 0) > 0)
	{
		if (WIFEXITED(status))
			code = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			code = 128 + WTERMSIG(status);
	}
	while (wait(NULL) > 0)
		;
	ft_free_exit(pipes, var, code);
}
