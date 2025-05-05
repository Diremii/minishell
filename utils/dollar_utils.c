/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:20:28 by ttremel           #+#    #+#             */
/*   Updated: 2025/05/05 16:47:53 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	is_blacklisted(char c)
{
	if ((c >= '\a' && c <= '\v') || c == '\"' || c == '\''
		|| c == ']' || c == '[' || c == '\0' || c == ' ' || c == '['
		|| c == '~' || c  == '/' || c == '`' || c == '>' || c == '='
		|| c == ':' || c == ';' || c == '{' || c == '+'
		|| c == '}' || c == '(' || c == ')' || c == '&'
		|| c == '^' || c == '%' || c == '#' || c == '!'
		|| c == '<' || c == ',' || c == '.' || c == 92)
		return (1);
	return (0);
}

char	*lst_to_str(t_list *head)
{
	t_list	*tmp;
	char	*str;
	char	*new_str;

	str = ft_strdup("");
	new_str = NULL;
	tmp = head;
	while (tmp)
	{
		new_str = ft_strjoin(str, (char *)tmp->content);
		free(str);
		str = new_str;
		tmp = tmp->next;
	}
	return (new_str);
}

char	*cut_name(char *str)
{
	size_t	i;
	char	*name;

	i = 0;
	if (str[0] == '?')
		return (ft_strdup("?"));
	while (str[i] && str[i] != '$' && !is_blacklisted(str[i]))
		i++;
	name = ft_strndup(str, i);
	return (name);
}
