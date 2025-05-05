/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 13:28:42 by ttremel           #+#    #+#             */
/*   Updated: 2025/05/05 11:45:15 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	child_process(t_cmd **cmd, t_data *data, int p_fd[2])
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	if (redir_in(cmd))
		exit(1);
	close(p_fd[0]);
	if (dup2(p_fd[1], STDOUT_FILENO) == -1)
	{
		perror("dup2");
		close_fd(p_fd);
		exit(1);
	}
	close(p_fd[1]);
	if (redir_out(cmd))
		exit(1);
	ft_execve((*cmd), data, p_fd);
	clear_history_data(data);
	close_in_child(&data->cmd);
	free_in_fork(data);
	exit(0);
}

static void	parent_process(t_cmd **cmd, int p_fd[2])
{
	close(p_fd[1]);
	if (dup2(p_fd[0], STDIN_FILENO) == -1)
	{
		perror("dup2");
		close_fd(p_fd);
		exit(1);
	}
	close(p_fd[0]);
	if ((*cmd)->redir_out)
		close_all(&(*cmd)->redir_out);
	if ((*cmd)->redir_in)
		close_all(&(*cmd)->redir_in);
}

static int	pipe_and_fork(t_cmd **cmd, t_data *data)
{
	int		p_fd[2];

	if (pipe(p_fd) == -1)
	{
		perror("pipe");
		return (1);
	}
	data->last_pid = fork();
	if (data->last_pid < 0)
		return (1);
	if (data->last_pid == 0)
		child_process(cmd, data, p_fd);
	else
		parent_process(cmd, p_fd);
	return (0);
}

static int	last_process(t_cmd **cmd, t_data *data)
{
	if ((*cmd)->cmd && (ft_strcmp((*cmd)->flags[0], "cd\0") == 0
			|| (ft_strcmp((*cmd)->flags[0], "export\0") == 0
				&& (*cmd)->flags[1])))
	{
		ft_execve((*cmd), data, NULL);
		return (0);
	}
	execute_fork(*cmd, data);
	close(0);
	wait_all_pid(data);
	return (0);
}

int	exec_cmd(t_data *data)
{
	t_cmd	*cmd;

	cmd = data->cmd;
	//ft_printf_fd("test\n", 2);
	if (g_sig == SIGINT)
	{
		//ft_printf_fd("g_sig : %d\n", 2, g_sig);
		return (0);
	}
	check_all_access(cmd);
	if (cmdsize(data->cmd) <= 1)
	{
		single_process(data);
		dup2(STDOUT_FILENO, 0);
		dup2(STDIN_FILENO, 1);
		return (0);
	}
	while (cmd->next)
	{
		pipe_and_fork(&cmd, data);
		cmd = cmd->next;
	}
	last_process(&cmd, data);
	dup2(STDOUT_FILENO, 0);
	dup2(STDIN_FILENO, 1);
	return (0);
}
