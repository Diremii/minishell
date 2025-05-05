/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 15:42:06 by ttremel           #+#    #+#             */
/*   Updated: 2025/05/05 13:41:46 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*sanitize_line(char *line, char *lim, bool replace_dollar,
				size_t lim_size)
{
	t_data	*data;
	char	*new_line;

	if (!line)
		return (NULL);
	if (line[0] == '\0')
		return (line);
	if (!replace_dollar)
		return (line);
	if (ft_strncmp(lim, line, lim_size + 1) == 0)
		return (line);
	data = get_data(NULL);
	new_line = replace_dollar_in_str(line, data, true);
	free(line);
	if (!new_line)
		return (NULL);
	return (new_line);
}

static void	write_in_here_doc(int fd, char *lim,
				bool replace_dollar, size_t lim_size)
{
	char	*line;
	size_t	num_line;

	line = NULL;
	num_line = 0;
	while (1)
	{
		line = readline("here_doc> ");
		num_line++;
		line = sanitize_line(line, lim, replace_dollar, lim_size);
		if (!line || ft_strncmp(lim, line, lim_size + 1) == 0)
		{
			if (!line)
				ft_printf_fd(ERR_HERE_DOC, 2, MINISHELL_W, num_line, lim);
			break ;
		}
		if (g_sig == SIGINT)
		{
			free(line);
			return ;
		}
		ft_printf_fd("%s\n", fd, line);
		free(line);
	}
	free(line);
}

static int	create_here_doc(int fd, char *lim, t_cmd **cmd)
{
	size_t	lim_size;
	char	*tmp_lim;
	bool	replace_dollar;

	replace_dollar = true;
	lim_size = 0;
	if (ft_strchr(lim, '\'') || ft_strchr(lim, '\"'))
		replace_dollar = false;
	tmp_lim = get_flag(lim, &lim_size, false);
	keep_fd_n_cmd_n_str(NULL, fd, tmp_lim, false);
	if (!tmp_lim)
	{
		close_in_child(cmd);
		close_in_child(&get_data(NULL)->cmd);
		free_in_fork(get_data(NULL));
		return (cmd_clear(cmd), -1);
	}
	lim_size = ft_strlen(tmp_lim);
	write_in_here_doc(fd, tmp_lim, replace_dollar, lim_size);
	free(tmp_lim);
	close_in_child(cmd);
	close_in_child(&get_data(NULL)->cmd);
	free_in_fork(get_data(NULL));
	cmd_clear(cmd);
	return ((void)close(fd), 0);
}

static void	heredoc_process(int fd, char *lim, t_cmd **cmd)
{
	get_data(NULL)->last_pid = fork();
	if (get_data(NULL)->last_pid == -1)
		unlink(HEREDOC_FILE);
	if (get_data(NULL)->last_pid == 0)
	{
		signal(SIGINT, here_doc_sig);
		signal(SIGQUIT, SIG_IGN);
		clear_history_data(get_data(NULL));
		keep_fd_n_cmd_n_str(cmd, fd, NULL, false);
		if (create_here_doc(fd, lim, cmd) == -1)
		{
			close(fd);
			exit(EXIT_FAILURE);
		}
		exit(0);
	}
	wait_pid(get_data(NULL));
	if (get_data(NULL)->exit_status == 130)
	{
		unlink(HEREDOC_FILE);
		close(fd);
		g_sig = SIGINT;
		return ;
	}
	close(fd);
}

int	here_doc(char *lim, t_cmd **cmd)
{
	int	fd[2];

	fd[0] = -1;
	fd[1] = -1;
	get_data(NULL)->in_fork = true;
	if (g_sig == SIGINT)
		return (-1);
	if (access(HEREDOC_FILE, F_OK) != -1)
		unlink(HEREDOC_FILE);
	fd[0] = open(HEREDOC_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (fd[0] == -1)
		return (-1);
	heredoc_process(fd[0], lim, cmd);
	if (g_sig == SIGINT)
	{
		close_in_child(cmd);
		return (-1);
	}
	signal(SIGINT, SIG_IGN);
	fd[1] = open(HEREDOC_FILE, O_RDONLY, 0777);
	if (fd[1] == -1)
		return (-1);
	unlink(HEREDOC_FILE);
	g_sig = 0;
	return (fd[1]);
}
