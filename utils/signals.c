/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 11:17:07 by humontas          #+#    #+#             */
/*   Updated: 2025/05/05 13:41:58 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	readline_signal(int sig)
{
	(void)sig;
	if (!get_data(NULL)->in_fork)
	{
		printf("\n");
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		get_data(NULL)->exit_status = 130;
	}
	else
		get_data(NULL)->in_fork = false;
}

void	here_doc_sig(int sig)
{
	(void)sig;
	printf("\n");
	rl_replace_line("", 0);
	rl_on_new_line();
	close_in_child(&get_data(NULL)->cmd);
	free_in_fork(get_data(NULL));
	keep_fd_n_cmd_n_str(NULL, -1, NULL, true);
	exit(130);
}
