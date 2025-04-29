/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_command.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 16:10:39 by humontas          #+#    #+#             */
/*   Updated: 2025/04/29 18:48:50 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_opperator(char c)
{
	if (c == '|' || c == '<' || c == '>')
		return (1);
	return (0);
}

static char	*get_str(char *input, size_t *i, size_t j)
{
	char	*str;

	str = NULL;
	while (input[*i] && input[*i] != ' ' && !is_opperator(input[*i]))
	{
		if (input[*i] == '\"')
		{
			(*i)++;
			while (input[*i] && input[*i] != '\"')
				(*i)++;
		}
		else if (input[*i] == '\'')
		{
			(*i)++;
			while (input[*i] && input[*i] != '\'')
				(*i)++;
		}
		if (input[*i] == '\0')
			return (ft_strndup(input + j, *i - j));
		(*i)++;
	}
	str = ft_strndup(input + j, *i - j);
	return (str);
}

char	*get_flag(char *input, size_t *i, bool replace_dolar, bool keep_quote)
{
	size_t	j;
	char	*str;
	char	*tmp;

	j = *i;
	str = get_str(input, i, j);
	if (str && str[0] == '\0')
	{
		free(str);
		return (NULL);
	}
	if (!str)
		return (NULL);
	if (replace_dolar)
	{
		tmp = str;
		str = replace_dollar_in_str(str, get_data(NULL), false);
		free(tmp);
	}
	if (!keep_quote)
		str = cut_quote(str);
	return (str);
}

void	handle_args(char *input, size_t *i, t_token **tokens)
{
	char	*flag;

	flag = NULL;
	while (input[*i] || !is_opperator(input[*i]))
	{
		while (input[*i] && input[*i] == ' ' && !is_opperator(input[*i]))
			(*i)++;
		if (!input[*i] || is_opperator(input[*i]))
			return ;
		flag = get_flag(input, i, true, false);
		if (!flag)
			return ;
		add_token_to_list(tokens, flag, ARG);
		free(flag);
	}
}

void	handle_command(char *input, size_t *i, t_token **tokens)
{
	char	*flag;

	if (is_opperator(input[*i]) || input[*i] == '\0')
		return ;
	flag = get_flag(input, i, true, false);
	if (!flag)
		return ;
	add_token_to_list(tokens, flag, CMD);
	free(flag);
	if (!input[*i - 1])
		return ;
	handle_args(input, i, tokens);
}
