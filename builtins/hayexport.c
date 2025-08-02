/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hayexport.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 16:55:37 by hshehab           #+#    #+#             */
/*   Updated: 2024/12/07 16:09:47 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

char	*extract_first_part(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '=')
	{
		i++;
	}
	return (ft_substr(str, 0, i));
}

char	*extract_second_part(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '=')
	{
		i++;
	}
	if (!str[i])
		return (NULL);
	return (ft_substr(str, i + 1, ft_strlen(str) - i - 1));
}

void	update_env(char *str, t_env *ptr)
{
	char	*header_no_equal;
	char	*header_equal;
	char	*second;
	char	*full_str;

	full_str = NULL;
	header_no_equal = extract_first_part(str);
	header_equal = ft_strjoin(header_no_equal, "=");
	free(header_no_equal);
	second = extract_second_part(str);
	full_str = ft_strjoin(header_equal, second);
	free(second);
	free(header_equal);
	free(ptr->string);
	ptr->string = full_str;
}

void	found_env_noequal(char *str, t_env *env)
{
	t_env	*ptr;
	char	*temp;

	ptr = env;
	while (ptr)
	{
		temp = extract_first_part(ptr->string);
		if (!ft_strcmp(temp, str))
		{
			free(temp);
			return ;
		}
		free(temp);
		ptr = ptr->next;
	}
	pushtoback_env(env, str, 1);
}

void	handle_env_name(char *name, t_minishell *mini, int *flag)
{
	if (!is_valid_env_name(name))
	{
		perror("export: not a valid identifier\n");
		*flag = 1;
		return ;
	}
	found_env_noequal(name, mini->env);
}
