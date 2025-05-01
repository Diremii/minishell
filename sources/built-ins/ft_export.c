/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: humontas <humontas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 14:23:05 by humontas          #+#    #+#             */
/*   Updated: 2025/05/01 11:22:52 by humontas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*get_next_min(char **envp, char *prev)
{
	int		i;
	char	*min;

	if (!envp || !envp[0])
		return (NULL);
	min = envp[0];
	i = 1;
	while (envp[i])
	{
		if (ft_strccmp(min, envp[i], '=') < 0)
			min = envp[i];
		i++;
	}
	i = 0;
	while (envp[i])
	{
		if (ft_strccmp(envp[i], prev, '=') > 0
			&& ft_strccmp(envp[i], min, '=') < 0)
			min = envp[i];
		i++;
	}
	return (min);
}

static void	print_envp(char **envp)
{
	int		i;
	char	*sub;
	char	*min;

	i = 0;
	min = "";
	while (envp[i])
	{
		min = get_next_min(envp, min);
		if (ft_strchr(min, '='))
		{
			sub = ft_strndup(min, ft_strlen(min) - \
				ft_strlen(ft_strchr(min, '=')) + 1);
			if (ft_strncmp(min, "_=", 1))
				ft_printf_fd("%s%s\"%s\"\n", 1, "declare -x ", sub,
					ft_strchr(min, '=') + 1);
			free(sub);
		}
		else
			ft_printf_fd("declare -x %s\n", 1, min);
		i++;
	}
}

static void	set_env_var(t_data *data, const char *new_var)
{
	int		i;

	i = 0;
	while (data->envp[i])
	{
		if (!ft_strccmp(new_var, data->envp[i], '='))
		{
			if (!ft_strchr((char *)new_var, '='))
				return ;
			free(data->envp[i]);
			data->envp[i] = ft_strdup((char *)new_var);
			return ;
		}
		i++;
	}
	data->envp = expand_alloc(data->envp, i, i + 2);
	if (!data->envp)
		return ;
	data->envp[i] = ft_strdup((char *)new_var);
	data->envp[i + 1] = NULL;
}

static void	update_or_create_env_var(t_data *data, char *arg)
{
	int	j;

	j = 1;
	if (arg[0] == '_' && arg[1] == '=')
		return ;
	if (!arg || (!ft_isalpha(arg[0]) && arg[0] != '_'))
	{
		ft_printf_fd(ERR_ID, 2, MINISHELL, arg);
		data->exit_status = 1;
		return ;
	}
	while (arg[j] && arg[j] != '=')
	{
		if (!ft_isalnum(arg[j]) && arg[j] != '_')
		{
			ft_printf_fd(ERR_ID, 2, MINISHELL, arg);
			data->exit_status = 1;
			return ;
		}
		j++;
	}
	set_env_var(data, arg);
}

void	ft_export(t_data *data, char **args)
{
	int	i;

	if (size_of_list(args) == 1)
	{
		print_envp(data->envp);
		return ;
	}
	i = 1;
	while (args[i])
	{
		update_or_create_env_var(data, args[i]);
		i++;
	}
}
