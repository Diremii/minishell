/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_handle.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 13:34:39 by ttremel           #+#    #+#             */
/*   Updated: 2025/05/05 15:43:28 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	add_char_to_lst(t_list **head, char *str, size_t *i)
{
	t_list	*new;
	char	*tmp;

	tmp = ft_strndup(str + *i, 1);
	if (!tmp)
	{
		ft_lstclear(head, free);
		return (1);
	}
	new = ft_lstnew(tmp);
	if (!new)
	{
		ft_lstclear(head, free);
		free(tmp);
		return (1);
	}
	ft_lstadd_back(head, new);
	*i += 1;
	return (0);
}

static int	put_var_in_lst(char *str, t_list **head, char quote, size_t *i)
{
	t_list	*new;

	new = NULL;
	if (quote != '<' && quote != '\'' && str[*i] == '$'
		&& !is_not_valid_char(str[*i + 1]))
	{
		new = handle_dollars(str, i, quote, get_data(NULL));
		if (!new)
		{
			ft_lstclear(head, free);
			return (1);
		}
		ft_lstadd_back(head, new);
	}
	else
		if (add_char_to_lst(head, str, i))
			return (1);
	return (0);
}

static int	check_end_heredoc(char *str, size_t i, char quote)
{
	static size_t	count = 0;
	static bool		end_space = false;
	static char		h_quote = 0;	

	if (quote == '<' && !count)
		count = 3;
	if (count > 1)
		count--;
	if (count == 1 && !end_space && (str[i] != ' ' && str[i] != '\t'))
		end_space = true;
	if (!h_quote && (str[i] == '\'' || str[i] == '\"'))
		h_quote = str[i];
	else if (str[i] == '\0' || h_quote == str[i])
		h_quote = 0;
	if (!str[i] || (end_space && (str[i] == ' ' || str[i] == '|'
		|| str[i] == '\t' || str[i] == '<' || str[i] == '>') && !h_quote))
	{
		end_space = false;
		count = 3;
		if (str[i] && str[i] == '<' && str[i + 1] == '<')
			return (0);
		count = 0;
		return (1);
	}
	return (0);
}

static void	get_all_var(t_list **head, char *str,
	t_data *data, bool force_convert)
{
	size_t	i;
	char	quote;

	(void)data;
	i = 0;
	quote = 0;
	if (force_convert)
		quote = '\"';
	while (str[i])
	{
		if (!force_convert && !quote && (str[i] == '\"' || str[i] == '\''
				|| (str[i] == '<' && str[i + 1] == '<')))
			quote = str[i];
		else if (!force_convert && quote != '<' && str[i] == quote)
			quote = 0;
		else if (!force_convert && check_end_heredoc(str, i, quote))
			quote = 0;
		if (put_var_in_lst(str, head, quote, &i))
			return ;
	}
	check_end_heredoc(str, i, quote);
}

char	*replace_dollar_in_str(char *str, t_data *data, bool force_convert)
{
	t_list	*head;
	char	*new_str;

	if (!str || str[0] == '\0')
		return (NULL);
	head = NULL;
	get_all_var(&head, str, data, force_convert);
	new_str = lst_to_str(head);
	ft_lstclear(&head, free);
	if (!new_str)
		return (NULL);
	return (new_str);
}
