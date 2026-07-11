*This project has been created as part of the 42 curriculum by humontas, ttremel*

# Minishell

A bash-like shell implemented in C. The goal was to recreate a functional shell from scratch, handling command parsing, execution, pipes, redirections and environment variables.

## Features

- **Command execution** — absolute, relative paths and PATH lookup
- **Built-ins** — `cd`, `echo`, `env`, `exit`, `export`, `pwd`, `unset`
- **Pipes** — `cmd1 | cmd2 | cmd3`
- **Redirections** — `>`, `>>`, `<`, `<<` (heredoc)
- **Environment variables** — `$VAR` expansion
- **Signals** — `Ctrl+C`, `Ctrl+D`, `Ctrl+\` handled properly
- **History** — zsh-style command history

## Build

```bash
make
./minishell
```
