/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   pipex.h                                            :+:    :+:            */
/*                                                     +:+                    */
/*   By: jingyandong <jingyandong@student.codam.      +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/09/10 17:55:24 by jingyandong   #+#    #+#                 */
/*   Updated: 2025/10/01 16:21:30 by jdong         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# define ERROR_FILE 1
# define ERROR_SYS 2
# define ERROR_CMD 3
# define EXIT_CMD_NOEXC 126
# define EXIT_NOCMD 127

# include <stdio.h> // to delete

/* * **cmd, *path all malloc*/
typedef struct s_cmd
{
	char	**cmd;
	char	*path;
}				t_cmd;

/* * **env_path and cmd[], all malloc*/
typedef struct s_var
{
	int		infd;
	int		outfd;
	int		exit;
	int		count;
	char	**env_path;
	t_cmd	cmds[];
}				t_var;

// Exiting
void	ft_error_openfd(t_var *var);
void	ft_error_malloc(t_var *var, char *mes);
void	ft_error_failure(t_var *var, char *str, int **pipes, int n);
void	ft_free_exit(int **pipes, t_var *var, int code);
void	ft_error_printing(char *mes);

//free func
void	free_cmds(t_cmd cmd);
void	free_2d_arr(char **arr);
void	free_var(t_var *var);
void	free_pipes(int **pipes, int n);

//Init var
t_var	*initialize_var(int argc, char **envp);
void	*create_env_path(char **envp);

//Helper func: handle commands and open close fd.
void	parse_commands(t_var *var, char **argv);
void	open_files(t_var *var, char **argv);
void	close_pipes(int **pipes, t_var *var, int n);
void	parent_close_file(t_var *var, int i, int **pipes);

//pipe
void	pipe_command(t_var *var);
int		**create_pipes(t_var *var);
int		create_process(t_var *var, int **pipes);
int		dup_files(t_var *var, int *file, int **pipes, int i);
void	execve_cmd(t_var *var, int i);

#endif