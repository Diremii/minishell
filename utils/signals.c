/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: humontas <humontas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 11:17:07 by humontas          #+#    #+#             */
/*   Updated: 2025/05/02 07:59:31 by humontas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	readline_signal(int sig)
{
	g_sig = sig;
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	get_data(NULL)->exit_status = 130;
}

void	heredoc_signal(int sig)
{
	g_sig = sig;
	printf("%d\n", sig);
	ioctl(0, TIOCSTI, "\n");
	rl_on_new_line();
	rl_replace_line("", 0);
}

void	here_doc_sig(int sig)
{
	(void)sig;
	printf("\n");
	rl_replace_line("", 0);
	rl_on_new_line();
	clear_all(get_data(NULL), NULL);
	free_all(get_data(NULL));
	keep_fd_n_cmd_n_str(NULL, -1, NULL, true);
	get_data(NULL)->exit_status = 130;
	g_sig = SIGINT;
	exit(130);
}
