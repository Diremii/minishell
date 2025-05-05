/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 11:15:05 by humontas          #+#    #+#             */
/*   Updated: 2025/05/05 13:42:10 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	g_sig;

static char	**envp_dup(char **envp)
{
	int		i;
	int		j;
	char	**new_envp;

	new_envp = malloc(sizeof(char *) * (size_of_list(envp) + 1));
	if (!new_envp)
		return (NULL);
	j = 0;
	i = 0;
	while (envp[i])
	{
		if (ft_strchr(envp[i], '='))
		{
			new_envp[j] = ft_strdup(envp[i]);
			if (!new_envp[j])
			{
				free_tab(new_envp);
				return (NULL);
			}
			j++;
		}
		i++;
	}
	new_envp[j] = NULL;
	return (new_envp);
}

static int	init_program(t_data **data, t_history *history, char **envp)
{
	*data = get_data(history);
	if (!*data)
		return (0);
	(*data)->envp = envp_dup(envp);
	if (!(*data)->envp)
		return (0);
	(*data)->exit_status = 0;
	return (1);
}

static int	handle_input(t_data *data, char **input)
{
	*input = readline("minishell$ ");
	if (!*input)
	{
		printf("exit\n");
		return (0);
	}
	signal(SIGINT, readline_signal);
	data->tokens = init_token(*input, data);
	add_to_history(&data->history, *input);
	return (1);
}

static void	signals_init(void)
{
	g_sig = 0;
	get_data(NULL)->in_fork = false;
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, readline_signal);
}

static void	free_n_exit(t_data *data)
{
	int	exit_status;

	exit_status = data->exit_status;
	free_all(data);
	exit(exit_status);
}

int	main(int ac, char **av, char **envp)
{
	t_data		*data;
	t_history	history;
	char		*input;

	(void)ac;
	(void)av;
	init_history(&history);
	if (!init_program(&data, &history, envp))
		return (1);
	while (1)
	{
		signals_init();
		if (!handle_input(data, &input))
			break ;
		if (!data->tokens || init_parsing(input, data->tokens, data))
		{
			clear_all(data, input);
			continue ;
		}
		get_command(data->tokens, data);
		exec_cmd(data);
		clear_all(data, input);
	}
	free_n_exit(data);
}
