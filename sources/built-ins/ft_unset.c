/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: humontas <humontas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 13:51:29 by humontas          #+#    #+#             */
/*   Updated: 2025/04/30 18:34:51 by humontas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	unset_env_var(t_data *data, const char *arg)
{
	int	j;

	j = 0;
	if (arg[0] == '_' && (arg[1] == '\0' || arg[1] == '='))
		return ;
	while (data->envp[j])
	{
		if (!ft_strncmp(arg, data->envp[j], ft_strlen(arg)) && \
			(data->envp[j][ft_strlen(arg)] == '='
			|| data->envp[j][ft_strlen(arg)] == '\0'))
		{
			free(data->envp[j]);
			while (data->envp[j])
			{
				data->envp[j] = data->envp[j + 1];
				j++;
			}
			break ;
		}
		j++;
	}
}

void	ft_unset(t_data *data, char **args)
{
	int	i;

	i = 0;
	while (args[i])
	{
		unset_env_var(data, args[i]);
		i++;
	}
}
