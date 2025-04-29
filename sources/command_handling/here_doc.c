/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 15:42:06 by ttremel           #+#    #+#             */
/*   Updated: 2025/04/29 13:48:00 by ttremel          ###   ########.fr       */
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
	if (line[0] == '\n' && line[1] == '\0')
		return (line);
	line[ft_strlen(line) - 1] = 0;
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
		ft_printf_fd("here_doc> ", 2);
		line = get_next_line(0);
		num_line++;
		line = sanitize_line(line, lim, replace_dollar, lim_size);
		if (!line || ft_strncmp(lim, line, lim_size + 1) == 0)
		{
			if (!line)
				ft_printf_fd(ERR_HERE_DOC, 2, MINISHELL_W, num_line, lim);
			break ;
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
	tmp_lim = get_flag(lim, &lim_size, false, false);
	if (!tmp_lim)
	{
		clear_all(get_data(NULL), NULL);
		free_all(get_data(NULL));
		cmd_clear(cmd);
		return (-1);
	}
	lim_size = ft_strlen(tmp_lim);
	write_in_here_doc(fd, tmp_lim, replace_dollar, lim_size);
	free(tmp_lim);
	clear_all(get_data(NULL), NULL);
	free_all(get_data(NULL));
	cmd_clear(cmd);
	return (0);
}

int	here_doc(char *lim, t_cmd **cmd)
{
	int		fd[2];
	char	*file;

	file = "./.nfs0000000000";
	if (access(file, F_OK) != -1)
		unlink(file);
	fd[0] = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (fd[0] == -1)
		return (-1);
	get_data(NULL)->last_pid = fork();
	if (get_data(NULL)->last_pid == -1)
		return (-1);
	if (get_data(NULL)->last_pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		if (create_here_doc(fd[0], lim, cmd) == -1)
			exit(1);
		close(fd[0]);
		exit(0);
	}
	wait_pid(get_data(NULL));
	fd[1] = open(file, O_RDONLY, 0777);
	if (fd[1] == -1)
		return (-1);
	unlink(file);
	return (fd[1]);
}
