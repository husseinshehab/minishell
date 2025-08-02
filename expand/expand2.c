/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 16:12:23 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/10 16:05:59 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./../includes/minishell.h"

char	*quotes_helper(char *str, int *i, int *j, t_env *env)
{
	char	*sub;
	char	*result;

	(*i)++;
	*j = *i;
	while (str[*j] && str[*j] != '\"')
		(*j)++;
	sub = ft_substr(str, *i, *j - *i);
	result = expand(sub, env);
	free(sub);
	if (str[*j])
		*i = *j + 1;
	return (result);
}

char	*quotes_helper_heredoc(char *str, int *i, int *j)
{
	char	*sub;

	(*i)++;
	*j = *i;
	while (str[*j] && str[*j] != '\"')
		(*j)++;
	sub = ft_substr(str, *i, *j - *i);
	if (str[*j])
		*i = *j + 1;
	return (sub);
}

char	*qoutes_helper1(char *str, int *i, int *j)
{
	char	*result;

	(*i)++;
	*j = *i;
	while (str[*j] && str[*j] != '\'')
		(*j)++;
	result = ft_substr(str, *i, *j - *i);
	if (str[*j])
		*i = *j + 1;
	return (result);
}

char	*quotes_helper2(char *str, int *i, int *j, t_env *env)
{
	char	*sub;
	char	*result;

	*j = *i;
	while (str[*j] && str[*j] != '\'' && str[*j] != '\"')
		(*j)++;
	sub = ft_substr(str, *i, *j - *i);
	result = expand(sub, env);
	free(sub);
	*i = *j;
	return (result);
}

char	*quotes_helper2_heredoc(char *str, int *i, int *j)
{
	char	*sub;

	*j = *i;
	while (str[*j] && str[*j] != '\'' && str[*j] != '\"')
		(*j)++;
	sub = ft_substr(str, *i, *j - *i);
	*i = *j;
	return (sub);
}
