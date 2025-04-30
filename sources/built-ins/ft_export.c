/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: humontas <humontas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 14:23:05 by humontas          #+#    #+#             */
/*   Updated: 2025/04/30 14:05:23 by humontas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	print_envp(char **envp)
{
	int		i;
	char	*sub;

	i = 0;
	while (envp[i])
	{
		if (ft_strchr(envp[i], '='))
		{
			sub = ft_strndup(envp[i], ft_strlen(envp[i]) - \
				ft_strlen(ft_strchr(envp[i], '=')) + 1);
			if (ft_strncmp(envp[i], "_=", 1))
				ft_printf_fd("%s%s\"%s\"\n", 1, "declare -x ", sub,
					ft_strchr(envp[i], '=') + 1);
			free(sub);
		}
		else
			ft_printf_fd("declare -x %s\n", 1, envp[i]);
		i++;
	}
}

static void	sort_envp(char **envp)
{
	char	*tmp;
	int		i;
	int		j;

	i = 0;
	while (envp[i])
	{
		j = 0;
		while (envp[j] && envp[j + 1])
		{
			if (ft_strccmp(envp[j], envp[j + 1], '=') > 0)
			{
				tmp = envp[j];
				envp[j] = envp[j + 1];
				envp[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

static int	update_env_var(char **envp, const char *new_var,
	char *key_new_var, int i)
{
	char	*key_envp;

	key_envp = get_env_key(envp[i]);
	if (!strcmp(key_new_var, key_envp))
	{
		if (!ft_strchr((char *)new_var, '=') && ft_strchr(envp[i], '='))
		{
			free(key_envp);
			return (0);
		}
		free(envp[i]);
		envp[i] = ft_strdup((char *)new_var);
		free(key_envp);
		return (1);
	}
	free(key_envp);
	return (0);
}

void	set_env_var(t_data *data, const char *new_var)
{
	int		i;
	char	*key_new_var;
	int		modified;

	i = 0;
	key_new_var = get_env_key((char *)new_var);
	while (data->envp[i])
	{
		modified = update_env_var(data->envp, new_var, key_new_var, i);
		if (modified)
		{
			free(key_new_var);
			return ;
		}
		i++;
	}
	free(key_new_var);
	data->envp = expand_alloc(data->envp, i, i + 2);
	if (!data->envp)
		return ;
	data->envp[i] = ft_strdup((char *)new_var);
	data->envp[i + 1] = NULL;
}

void	ft_export(t_data *data, char **args)
{
	int	i;

	if (size_of_list(args) == 2)
	{
		if (!args[1] || (!ft_isalpha(args[1][0]) && args[1][0] != '_'))
		{
			ft_printf_fd(ERR_ID, 2, MINISHELL, args[1]);
			return ;
		}
		i = 1;
		while (args[1][i] && args[1][i] != '=')
		{
			if (!ft_isalnum(args[1][i]) && args[1][i] != '_')
			{
				ft_printf_fd(ERR_ID, 2, MINISHELL, args[1]);
				return ;
			}
			i++;
		}
		set_env_var(data, args[1]);
	}
	sort_envp(data->envp);
	if (size_of_list(args) == 1)
		print_envp(data->envp);
}
