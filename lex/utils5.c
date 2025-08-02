/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils5.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 14:09:22 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/10 14:09:41 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	init_env(t_minishell *mini, char **env)
{
	int	i;

	i = 0;
	if (env == NULL || env[0] == NULL)
	{
		ifenv_null(mini, env);
	}
	else
	{
		while (env[i] != NULL)
		{
			mini->env = pushtoback_env(mini->env, env[i], 1);
			i++;
		}
	}
	remove_duplicate_from_node(mini->env);
	mini->env = pushtoback_env(mini->env, "status=0", 0);
	mini->env = pushtoback_env(mini->env, "?=0", 0);
	create_hidden_pwd(mini);
	create_hidden_oldpwd(mini);
}

void	free_mini(t_minishell *mini)
{
	freelinkedlist_ev(mini->env);
	free_tree(mini->tree);
	free(mini);
}
