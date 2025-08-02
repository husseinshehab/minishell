/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 14:37:44 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/10 15:24:37 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	free_quotes(char *temp, char *result, char *new, char **str)
{
	if (temp || result)
	{
		if (temp)
			free(temp);
		if (result)
			free(result);
		temp = NULL;
		result = NULL;
	}
	else
	{
		if (*str && new)
		{
			free(*str);
			*str = ft_strdup(new);
			free(new);
			new = NULL;
		}
	}
}

char	*quotes_norm2(t_node **head, int *i, int *j)
{
	char	*result;

	result = NULL;
	if ((*head)->next->string[*i] == '\"')
	{
		(*head)->heredoc_flag = true;
		result = quotes_helper_heredoc((*head)->next->string, i, j);
	}
	else if ((*head)->next->string[*i] == '\'')
	{
		(*head)->heredoc_flag = true;
		result = qoutes_helper1((*head)->next->string, i, j);
	}
	else
		result = quotes_helper2_heredoc((*head)->next->string, i, j);
	return (result);
}

int	quotes_norm(t_node **head, char *result, int *i, int *j)
{
	char	*temp;
	char	*new;

	new = ft_strdup("");
	if (!ft_strcmp((*head)->string, "<<"))
	{
		if ((*head)->next)
		{
			while ((*head)->next->string[*i])
			{
				result = quotes_norm2(head, i, j);
				temp = new;
				new = ft_strjoin(new, result);
				free_quotes(temp, result, NULL, NULL);
			}
			free_quotes(NULL, NULL, new, &(*head)->next->string);
			*head = (*head)->next->next;
		}
		return (1);
	}
	return (free(new), 0);
}

char	*quotes_norm1(t_node *head, t_env *env, int *i, int *j)
{
	char	*result;

	if (head->string[*i] == '\"')
		result = quotes_helper(head->string, i, j, env);
	else if (head->string[*i] == '\'')
		result = qoutes_helper1(head->string, i, j);
	else
		result = quotes_helper2(head->string, i, j, env);
	return (result);
}

void	quotes(t_node *head, t_env *env)
{
	int		i;
	int		j;
	char	*result;
	char	*new;
	char	*temp;

	while (head)
	{
		new = ft_strdup("");
		i = 0;
		if (quotes_norm(&head, result, &i, &j))
		{
			free(new);
			continue ;
		}
		while (head->string[i])
		{
			result = quotes_norm1(head, env, &i, &j);
			temp = new;
			new = ft_strjoin(new, result);
			free_quotes(temp, result, NULL, NULL);
		}
		free_quotes(NULL, NULL, new, &head->string);
		head = head->next;
	}
}

// void	quotes(t_node *head, t_env *env)
// {
// 	int		i;
// 	int		j;
// 	char	*result;
// 	char	*new;
// 	char	*temp;

// 	while (head)
// 	{
// 		new = ft_strdup("");
// 		i = 0;
// 		if (!ft_strcmp(head->string, "<<"))
// 		{
// 			if (head->next)
// 			{
// 				while (head->next->string[i])
// 				{
// 					if (head->next->string[i] == '\"')
// 					{
// 						head->heredoc_flag = true;
// 						result = quotes_helper_heredoc(head->next->string, &i,
// 								&j);
// 					}
// 					else if (head->next->string[i] == '\'')
// 					{
// 						head->heredoc_flag = true;
// 						result = qoutes_helper1(head->next->string, &i, &j);
// 					}
// 					else
// 						result = quotes_helper2_heredoc(head->next->string, &i,
// 								&j);
// 					temp = new;
// 					new = ft_strjoin(new, result);
// 					free_quotes(temp, result, NULL, NULL);
// 				}
// 				free_quotes(NULL, NULL, new, &head->next->string);
// 				head = head->next->next;
// 				continue ;
// 			}
// 		}
// 		while (head->string[i])
// 		{
// 			if (head->string[i] == '\"')
// 				result = quotes_helper(head->string, &i, &j, env);
// 			else if (head->string[i] == '\'')
// 				result = qoutes_helper1(head->string, &i, &j);
// 			else
// 				result = quotes_helper2(head->string, &i, &j, env);
// 			temp = new;
// 			new = ft_strjoin(new, result);
// 			free_quotes(temp, result, NULL, NULL);
// 		}
// 		free_quotes(NULL, NULL, new, &head->string);
// 		head = head->next;
// 	}
// }
