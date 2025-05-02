/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: humontas <humontas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 13:21:08 by ttremel           #+#    #+#             */
/*   Updated: 2025/05/02 11:58:18 by humontas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	close_fd(int fd[2])
{
	if (fd && fd[0] != -1)
		close(fd[0]);
	if (fd && fd[1] != -1)
		close(fd[1]);
}

void	close_all(t_redir **redir)
{
	t_redir	*current;

	current = *redir;
	while (current)
	{
		if (current->fd != -1)
			close(current->fd);
		current = current->next;
	}
}

void	free_n_close(int fd, void *ptr)
{
	if (fd != -1)
		close(fd);
	free(ptr);
}

void	free_in_fork(t_data *data)
{
	free_tab(data->envp);
	clear_all(data, NULL);
	free(data);
}

void	close_in_child(t_cmd **cmds)
{
	t_cmd	*current;

	current = *cmds;
	while (current)
	{
		close_all(&current->redir_in);
		close_all(&current->redir_out);
		current = current->next;
	}
}
