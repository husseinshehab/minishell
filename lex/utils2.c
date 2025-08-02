/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/30 22:33:30 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/10 14:09:39 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

t_node	*createnode(char *str, t_type type)
{
	t_node	*newnode;

	newnode = malloc(sizeof(t_node));
	if (newnode == NULL)
	{
		perror("Failed to allocate memory");
		exit(EXIT_FAILURE);
	}
	newnode->string = ft_strdup(str);
	if (newnode->string == NULL)
	{
		perror("Failed to allocate memory for data");
		exit(EXIT_FAILURE);
	}
	newnode->type = type;
	newnode->next = NULL;
	newnode->previous = NULL;
	newnode->heredoc_flag = false;
	return (newnode);
}

t_node	*pushtoback(t_node *head, char *str, t_type type)
{
	t_node	*ptr;
	t_node	*newnode;

	if (head == NULL)
	{
		return (createnode(str, type));
	}
	else
	{
		ptr = head;
		while (ptr->next != NULL)
		{
			ptr = ptr->next;
		}
		newnode = createnode(str, type);
		newnode->previous = ptr;
		ptr->next = newnode;
		return (head);
	}
}

t_node	*createnodeheredoc(char *str, t_type type, bool value)
{
	t_node	*newnode;

	newnode = malloc(sizeof(t_node));
	if (newnode == NULL)
	{
		perror("Failed to allocate memory");
		exit(EXIT_FAILURE);
	}
	newnode->string = ft_strdup(str);
	if (newnode->string == NULL)
	{
		perror("Failed to allocate memory for data");
		exit(EXIT_FAILURE);
	}
	newnode->type = type;
	newnode->next = NULL;
	newnode->previous = NULL;
	newnode->heredoc_flag = value;
	return (newnode);
}

t_node	*pushtoback_heredoc(t_node *head, char *str, t_type type, bool value)
{
	t_node	*ptr;
	t_node	*newnode;

	if (head == NULL)
	{
		return (createnodeheredoc(str, type, value));
	}
	else
	{
		ptr = head;
		while (ptr->next != NULL)
		{
			ptr = ptr->next;
		}
		newnode = createnodeheredoc(str, type, value);
		newnode->previous = ptr;
		ptr->next = newnode;
		return (head);
	}
}

void	ifenv_null(t_minishell *mini, char **env)
{
	char	*dir;
	char	buf[4096];
	char	*pwd;

	dir = getcwd(buf, sizeof(buf));
	if (env == NULL || env[0] == NULL)
	{
		pwd = ft_strjoin("PWD=", dir);
		mini->env = pushtoback_env(mini->env, pwd, 1);
		free(pwd);
		pwd = ft_strjoin("OLDPWD=", dir);
		mini->env = pushtoback_env(mini->env, pwd, 1);
		free(pwd);
		pwd = "SHLVL=1";
		mini->env = pushtoback_env(mini->env, pwd, 1);
	}
}
