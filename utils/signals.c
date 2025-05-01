/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: humontas <humontas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 11:17:07 by humontas          #+#    #+#             */
/*   Updated: 2025/05/01 12:45:12 by humontas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	handle_signal(int sig)
{
	if (sig == SIGINT && g_signal_pid == 0)
	{
		printf("\n");
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
		get_data(NULL)->exit_status = 130;
	}
	else if (sig == SIGINT)
		g_signal_pid = 130;
}

void	setup_signals(void)
{
	signal(SIGINT, handle_signal);
	signal(SIGQUIT, SIG_IGN);
}

void	here_doc_sig(int sig)
{
	if (sig == SIGINT)
	{
		printf("\n");
		rl_replace_line("", 0);
		rl_on_new_line();
		clear_all(get_data(NULL), NULL);
		free_all(get_data(NULL));
		keep_fd_n_cmd_n_str(NULL, -1, NULL, true);
		exit(130);
	}
}
