/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: humontas <humontas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/10 15:05:05 by ttremel           #+#    #+#             */
/*   Updated: 2025/05/02 10:29:50 by humontas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_sign(char c)
{
	return ((c == '-' || c == '+'));
}

static int	is_valid(char *num)
{
	ssize_t	i;
	ssize_t	n_zero;
	int		isnum;

	i = -1;
	n_zero = 0;
	isnum = 0;
	while (num[++i])
	{
		if (!ft_isdigit(num[i]))
		{
			if (!num[i + 1] || !is_sign(num[i])
				|| is_sign(num[i + 1]) || i++ != 0)
				return (0);
		}
		if (num[i] == '0' && !isnum)
		{
			n_zero++;
			continue ;
		}
		isnum = 1;
	}
	if (i - n_zero > 20)
		return (0);
	return (1);
}

static unsigned char	check_exit_arg(t_data *data, char **args)
{
	unsigned char	exit_code;
	__int128_t		very_big;
	int				err;

	err = !is_valid(args[1]);
	very_big = ft_ato128(args[1]);
	if (err || very_big > LLONG_MAX || very_big < LLONG_MIN)
	{
		ft_printf_fd(ERR_EXIT, 2, MINISHELL, args[1]);
		clear_all(data, NULL);
		free_all(data);
		exit(2);
	}
	exit_code = (unsigned char)very_big;
	return (exit_code);
}

void	ft_exit(t_data *data, char **args)
{
	unsigned char	exit_code;

	exit_code = 0;
	if (!data->cmd->prev && !data->cmd->next)
		ft_printf_fd("exit\n", 1);
	if (size_of_list(args) <= 1)
	{
		clear_history_data(data);
		close_in_child(&data->cmd);
		free_in_fork(data);
		exit(0);
	}
	exit_code = check_exit_arg(data, args);
	if (size_of_list(args) > 2)
	{
		ft_printf_fd("%sexit: too many arguments\n", 2, MINISHELL);
		data->exit_status = 1;
		return ;
	}
	clear_history_data(data);
	close_in_child(&data->cmd);
	free_in_fork(data);
	exit(exit_code);
}
