/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 16:24:03 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/10 14:06:19 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	main_fork(t_minishell *mini, int *status, int pid)
{
	if (pid == 0)
	{
		if (mini->tree && (mini->tree->type != WORD
				|| !is_builtin(mini->tree->value[0])))
			execute(mini, mini->tree, mini->env);
		exit(0);
	}
	else if (pid > 0)
	{
		waitpid(pid, status, 0);
		if (mini->tree && mini->tree->type == WORD
			&& is_builtin(mini->tree->value[0]))
			mini->exit_code = execute_builtin(mini->tree->value, mini);
		else
		{
			if (WIFEXITED(*status))
				mini->exit_code = WEXITSTATUS(*status);
			else
				mini->exit_code = 0;
		}
	}
	else
		exit(1);
}

int	main_cases(char *input, t_minishell *mini)
{
	if (!input)
		return (1);
	if (input[0] == '\0')
	{
		free(input);
		return (2);
	}
	mini->head = NULL;
	mini->tree = NULL;
	tokenize_input(mini, input);
	return (0);
}

void	main_helper(t_minishell *mini, int *status, char *input)
{
	int	pid;

	quotes(mini->head, mini->env);
	rearrange(&(mini->head));
	mini->tree = buildtree(mini->head);
	pid = fork();
	signal(SIGINT, ctrl_c_pressed_child);
	signal(SIGQUIT, ctrl_c_pressed_child);
	g_signal_num = 0;
	main_fork(mini, status, pid);
	if (g_signal_num != 0)
		mini->exit_code = g_signal_num;
	update_question_mark(mini);
	add_history(input);
	free(input);
	free_tree(mini->tree);
}

int	main_check_input(t_minishell *mini, char *input)
{
	if (!check_input(mini->head))
	{
		freelinkedlist_tok(mini->head);
		free(input);
		mini->exit_code = 1;
		update_question_mark(mini);
		return (0);
	}
	return (1);
}

int	main(int ac, char **av, char **env)
{
	char		*input;
	t_minishell	*mini;
	int			status;
	int			x;

	(void)ac;
	(void)av;
	mini = init_minishell();
	init_env(mini, env);
	update_shlvl(mini->env);
	while (1)
	{
		setup_signals();
		input = readline("|Minishell|->");
		x = main_cases(input, mini);
		if (x == 1)
			break ;
		else if (x == 2)
			continue ;
		if (!main_check_input(mini, input))
			continue ;
		main_helper(mini, &status, input);
	}
	return (freelinkedlist_ev(mini->env), free(mini), 0);
}
