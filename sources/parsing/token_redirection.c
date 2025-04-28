/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_redirection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 16:10:39 by humontas          #+#    #+#             */
/*   Updated: 2025/04/28 18:12:11 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../includes/minishell.h"

static bool	is_valid(char c)
{
	if (c == '<' || c == '>' || c == '|' || c == ' ' || c == '\t')
		return (false);
	return (true);
}

void	redirection_file_handling(char *input, t_token *tokens, size_t *i)
{
	size_t	size;
	t_token	*last_token;
	char	*word;

	size = (*i);
	last_token = tokens;
	while (input[(*i)] == ' ' || input[(*i)] == '\t')
		(*i)++;
	while (input[size] && is_valid(input[(*i)]))
		size++;
	while (last_token && last_token->next)
		last_token = last_token->next;
	if (last_token && last_token->type == HEREDOC)
		word = get_flag(input, i, false, true);
	else
		word = get_flag(input, i, true, false);
	if (!word)
		return ;
	add_token_to_list(&tokens, word, REDIR);
	free(word);
}
