/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   typing.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 17:18:29 by ttremel           #+#    #+#             */
/*   Updated: 2025/05/05 14:21:09 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	add_redir(t_token **tokens, t_redir **redir, t_cmd **cmd)
{
	t_redir	*new;
	int		ret;

	new = NULL;
	ret = 0;
	if ((*tokens) && (*tokens)->next)
	{
		new = new_redir((*tokens)->next->str, (*tokens)->type, cmd);
		if (!new)
		{
			redir_clear(redir);
			return (1);
		}
		if (new->fd == -1)
			ret = 2;
		redir_add_back(redir, new);
		if ((*tokens)->next)
			*tokens = (*tokens)->next->next;
	}
	return (ret);
}

int	add_in(t_cmd **cmd, t_token **current, int skip)
{
	int	ret;

	ret = skip;
	if (current && *current
		&& ((*current)->type == HEREDOC || (*current)->type == IN))
	{
		if (skip)
		{
			if ((*current)->next)
				(*current) = (*current)->next->next;
			return (2);
		}
		ret = add_redir(current, &(*cmd)->redir_in, cmd);
		if (ret == 1)
		{
			cmd_clear(cmd);
			return (1);
		}
	}
	return (ret);
}

int	add_out(t_cmd **cmd, t_token **current, int skip)
{
	int	ret;

	ret = skip;
	if (current && *current
		&& ((*current)->type == APPEND || (*current)->type == OUT))
	{
		if (skip)
		{
			if ((*current)->next)
				(*current) = (*current)->next->next;
			return (2);
		}
		ret = add_redir(current, &(*cmd)->redir_out, cmd);
		if (ret == 1)
		{
			cmd_clear(cmd);
			return (1);
		}
	}
	return (ret);
}

int	add_cmd(t_cmd **cmd, t_data *data)
{
	if ((*cmd)->flags && (*cmd)->flags[0])
	{
		(*cmd)->cmd = path_of((*cmd)->flags[0], data->envp);
		if (!(*cmd)->cmd)
		{
			free_tab((*cmd)->flags);
			redir_clear(&(*cmd)->redir_in);
			redir_clear(&(*cmd)->redir_out);
			return (1);
		}
	}
	return (0);
}
