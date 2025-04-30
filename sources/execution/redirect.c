/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 14:44:23 by ttremel           #+#    #+#             */
/*   Updated: 2025/04/30 17:26:20 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	dup_redir(t_redir **current, int fd)
{
	while (*current)
	{
		if ((*current)->fd == -1)
			return (1);
		if (dup2((*current)->fd, fd) == -1)
		{
			perror("dup2");
			return (1);
		}
		close((*current)->fd);
		*current = (*current)->next;
	}
	return (0);
}

int	redir_in(t_cmd **cmd)
{
	t_redir	*current;

	current = NULL;
	if ((*cmd)->redir_in)
	{
		current = (*cmd)->redir_in;
		if (dup_redir(&current, STDIN_FILENO))
		{
			close_all(&(*cmd)->redir_out);
			close_all(&current);
			clear_all(get_data(NULL), NULL);
			free_all(get_data(NULL));
			return (1);
		}
	}
	return (0);
}

int	redir_out(t_cmd **cmd)
{
	t_redir	*current;

	current = NULL;
	if ((*cmd)->redir_out)
	{
		current = (*cmd)->redir_out;
		if (dup_redir(&current, STDOUT_FILENO))
		{
			close_all(&current);
			clear_all(get_data(NULL), NULL);
			free_all(get_data(NULL));
			return (1);
		}
	}
	return (0);
}
