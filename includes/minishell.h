/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttremel <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 11:10:48 by humontas          #+#    #+#             */
/*   Updated: 2025/05/02 16:35:22 by ttremel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <dirent.h>
# include <signal.h>
# include <termios.h>
# include <sys/ioctl.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <curses.h>
# include "libft/libft.h"
# include "libft/printf/ft_printf.h"
# include "error.h"
# include "struct.h"

extern int	g_sig;

# define HEREDOC_FILE "/tmp/.heredoc"

/* HISTORY */
void	init_history(t_history *history);
void	add_to_history(t_history *history, const char *command);

/* TOKENS */
t_token	*init_token(char *input, t_data *data);
t_token	*add_token_to_list(t_token **head, char *str, t_token_type type);
t_list	*handle_dollars(char *str, size_t *i, char quote, t_data *data);
void	handle_command(char *input, size_t *i, t_token **tokens);
void	handle_operator(char *input, size_t *i, t_token **tokens);
void	get_dollar(char *input, size_t *i, t_token **tokens);
void	redirection_file_handling(char *input, t_token *tokens, size_t *i);
char	*replace_dollar_in_str(char *str, t_data *data, bool keep_space);
char	*path_of(char *cmd, char **env);
char	*cut_quote(char *str);
char	*get_flag(char *input, size_t *i, bool keep_quote);
int		is_not_valid_char(char c);

/* COMMAND */
t_redir	*new_redir(char *content, t_token_type type, t_cmd **cmd);
t_cmd	*new_cmd(char **args);
void	redir_add_back(t_redir **lst, t_redir *new);
void	cmd_add_back(t_cmd **lst, t_cmd *new);
int		get_command(t_token *tokens, t_data *data);
int		add_cmd(t_cmd **cmd, t_data *data);
int		add_out(t_cmd **cmd, t_token **current, int skip);
int		add_in(t_cmd **cmd, t_token **current, int skip);
int		here_doc(char *lim, t_cmd **cmd);

/* BUILT-INS */
void	ft_cd(t_data *data, char **args);
void	ft_export(t_data *data, char **args);
void	ft_exit(t_data *data, char **args);
void	ft_unset(t_data *data, char **args);
void	ft_env(t_data *data);
void	ft_echo(char **args);
void	ft_pwd(void);

/* EXEC */
void	ft_execve(t_cmd *cmd, t_data *data, int p_fd[2]);
void	close_fd(int fd[2]);
void	close_all(t_redir **redir);
void	free_n_close(int fd, void *ptr);
void	free_in_fork(t_data *data);
void	wait_all_pid(t_data *data);
void	wait_pid(t_data *data);
int		execute_fork(t_cmd *cmd, t_data *data);
int		ft_exec(t_data *data);
int		single_process(t_data *data);
int		exec_cmd(t_data *data);
int		redir_out(t_cmd **cmd);
int		redir_in(t_cmd **cmd);

/* PARSING */
int		is_empty_string(char *str);
int		init_parsing(char *str, t_token *tokens, t_data *data);

/* UTILS */
t_data	*get_data(t_history *history);
size_t	size_of_list(char **list);
size_t	cmdsize(t_cmd *cmds);
void	exit_error(char *str, int exit_code);
void	setup_signals(void);
void	keep_fd_n_cmd_n_str(t_cmd **cmd, int fd, char *str, bool clear);
void	close_in_child(t_cmd **cmds);
char	**expand_alloc(char **list, size_t old_size, size_t new_size);
char	*get_env_key(char *s);
char	*cut_name(char *str);
char	*lst_to_str(t_list *head);
int		is_not_valid_char(char c);

/* FREE */
void	free_tab(char **list);
void	cmd_clear(t_cmd **lst);
void	redir_clear(t_redir **lst);
void	clear_tokens(t_token **tokens);
void	clear_history_data(t_data *data);
void	clear_all(t_data *data, char *input);
void	free_all(t_data *data);

/* SIGNALS */
void	readline_signal(int sig);
void	here_doc_sig(int sig);

#endif