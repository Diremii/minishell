/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_set.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 12:27:01 by ttremel           #+#    #+#             */
/*   Updated: 2025/05/05 13:41:33 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static t_data	*set_data(t_history *history)
{
	t_data	*data;

	data = malloc(sizeof(t_data));
	if (!data)
		return (NULL);
	data->history = *history;
	data->envp = NULL;
	data->exit_status = 0;
	data->last_pid = 0;
	data->cmd = NULL;
	data->tokens = NULL;
	data->paths = NULL;
	data->in_fork = false;
	return (data);
}

t_data	*get_data(t_history *history)
{
	static t_data	*data = NULL;

	if (!data)
		data = set_data(history);
	return (data);
}

void	keep_fd_n_cmd_n_str(t_cmd **cmd, int fd, char *str, bool clear)
{
	static int		keep_fd = -1;
	static t_cmd	*keep_cmd = NULL;
	static char		*keep_str = NULL;

	if (fd != -1)
		keep_fd = fd;
	if (cmd && *cmd)
		keep_cmd = *cmd;
	if (str)
		keep_str = str;
	if (clear)
	{
		if (keep_cmd)
		{
			close_in_child(&keep_cmd);
			cmd_clear(&keep_cmd);
		}
		keep_cmd = NULL;
		if (keep_fd != -1)
			close(keep_fd);
		keep_fd = -1;
		if (keep_str)
			free(keep_str);
		keep_str = NULL;
	}
}
