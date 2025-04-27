/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_redirection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sovietguy <sovietguy@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 16:10:39 by humontas          #+#    #+#             */
/*   Updated: 2025/04/23 15:33:55 by sovietguy        ###   ########.fr       */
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
	char	*word;

	size = (*i);
	while (input[(*i)] == ' ' || input[(*i)] == '\t')
		(*i)++;
	while (input[size] && is_valid(input[(*i)]))
		size++;
	if (tokens && tokens->type == HEREDOC)
		word = get_flag(input, i, false, true);
	else
		word = get_flag(input, i, true, false);
	if (!word)
		return ;
	add_token_to_list(&tokens, word, REDIR);
	free(word);
}
