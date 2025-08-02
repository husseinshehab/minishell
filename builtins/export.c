/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 18:54:21 by hshehab           #+#    #+#             */
/*   Updated: 2024/12/07 16:09:35 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	handle_command(char **command, t_minishell *mini, int *flag)
{
	int	i;

	i = 1;
	while (command[i])
	{
		if (belongstozabta(command[i]))
		{
			perror("export");
			i++;
			*flag = 1;
			continue ;
		}
		if (ft_strchr(command[i], '='))
			ft_exort_helper(command, mini, i);
		else
			handle_env_name(command[i], mini, flag);
		i++;
	}
}

int	ft_export(char **command, t_minishell *mini)
{
	t_env	*new;
	int		flag;

	flag = 0;
	new = duplicate_env_list(mini);
	if (!command[1])
		return (bubble_sort_list(new), freelinkedlist_ev(new), 0);
	handle_command(command, mini, &flag);
	return (freelinkedlist_ev(new), flag);
}

void	ft_exort_helper(char **command, t_minishell *mini, int i)
{
	t_env	*ptr;

	ptr = foundenv(command[i], mini->env);
	if (ptr)
		update_env(command[i], ptr);
	else
		pushtoback_env(mini->env, command[i], 1);
}

t_env	*foundenv_helper(t_env *ptr, char *header)
{
	char	*trim;

	if (ft_strchr(ptr->string, '='))
	{
		trim = extract_first_part(ptr->string);
		if (!ft_strcmp(header, trim))
		{
			free(header);
			free(trim);
			return (ptr);
		}
		free(trim);
	}
	else
	{
		if (!ft_strcmp(header, ptr->string))
		{
			free(header);
			return (ptr);
		}
	}
	return (NULL);
}

t_env	*foundenv(char *str, t_env *env)
{
	t_env	*ptr;
	t_env	*ptr1;
	char	*header;
	int		i;

	ptr = env;
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '=')
			break ;
		i++;
	}
	header = ft_substr(str, 0, i);
	while (ptr)
	{
		ptr1 = foundenv_helper(ptr, header);
		if (ptr1)
			return (ptr1);
		ptr = ptr->next;
	}
	free(header);
	return (NULL);
}
