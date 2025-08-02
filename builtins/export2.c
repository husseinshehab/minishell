/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 13:35:20 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/07 16:11:31 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./../includes/minishell.h"

int	belongstozabta(char *s)
{
	int	i;
	int	j;

	if (belongsto(s[0]))
		return (1);
	i = 0;
	while (s[i] && s[i] != '=')
		i++;
	if (!s[i])
		return (0);
	j = 0;
	while (j < i)
	{
		if (belongsto(s[j]))
			return (1);
		j++;
	}
	return (0);
}

void	remove_duplicates(t_env *head)
{
	t_env	*current;

	current = head;
	while (current != NULL)
	{
		remove_duplicate_from_node(current);
		current = current->next;
	}
}

void	remove_duplicate_from_node(t_env *current)
{
	t_env	*prev;
	t_env	*temp;

	while (current != NULL)
	{
		prev = current;
		temp = current->next;
		while (temp != NULL)
		{
			if (!strcmp(current->string, temp->string))
			{
				prev->next = temp->next;
				free(temp->string);
				free(temp);
				temp = prev->next;
			}
			else
			{
				prev = temp;
				temp = temp->next;
			}
		}
		current = current->next;
	}
}

int	belongsto(char c)
{
	char	*str;

	str = "*/=-~!@#&^()";
	while (*str != '\0')
	{
		if (c == *str)
			return (1);
		str++;
	}
	return (0);
}

int	is_valid_env_name(char *str)
{
	int	i;

	i = 0;
	if (belongsto(str[0]) || ft_isdigit(str[0]) || str[0] == '=')
		return (0);
	while (str[i] != '\0' && str[i] != '=')
	{
		if (belongsto(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	if (str[i] == '=')
		return (0);
	return (1);
}
