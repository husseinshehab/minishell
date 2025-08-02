/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/30 22:41:46 by ldarsa            #+#    #+#             */
/*   Updated: 2024/11/12 09:47:16 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	extract_quotes_helper(int *i, int j, t_type *type, char *str)
{
	char	*str1;

	(*i)++;
	str1 = extract_quotes(str, i, j, type);
	free(str1);
}

void	extract_quotes_helper1(int *i, int j, t_type *type, char *str)
{
	char	*str1;

	(*i)++;
	str1 = extract_quotes1(str, i, j, type);
	free(str1);
}

char	*extract_quotes(char *str, int *i, int j, t_type *type)
{
	char	*rstr;
	char	*str1;

	*type = WORD;
	(*i)++;
	while (str[*i] != '\0' && str[*i] != '\"')
		(*i)++;
	if (str[*i] == '\0')
		return (printf("UNCLOSED DOUBLE QOUTES!\n"), NULL);
	if (str[(*i) + 1] == '\"')
		extract_quotes_helper(i, j, type, str);
	if (str[(*i)] != '\0' && str[(*i) + 1] == '\'')
		extract_quotes_helper1(i, j, type, str);
	if (str[*i] != '\0' && str[(*i)] != '|' && str[(*i)] != '>'
		&& str[(*i)] != '<' && str[(*i)] != ' ')
	{
		str1 = extract_cmd(str, i, j, type);
		free(str1);
		rstr = trim_my_token(str, j, ((*i) - 1));
		return (rstr);
	}
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i) - 1));
	return (rstr);
}

char	*extract_quotes1(char *str, int *i, int j, t_type *type)
{
	char	*rstr;
	char	*str1;

	*type = WORD;
	(*i)++;
	while (str[*i] != '\0' && str[*i] != '\'')
		(*i)++;
	if (str[*i] == '\0')
		return (printf("UNCLOSED SINGLE QOUTES!\n"), NULL);
	if (str[(*i)] != '|' && str[(*i)] != '>' && str[(*i)] != '<'
		&& str[(*i)] != ' ')
	{
		str1 = extract_cmd(str, i, j, type);
		free(str1);
		rstr = trim_my_token(str, j, ((*i) - 1));
		return (rstr);
	}
	if (str[(*i) + 1] == '\"')
		extract_quotes_helper(i, j, type, str);
	if (str[(*i) + 1] == '\'')
		extract_quotes_helper1(i, j, type, str);
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i) - 1));
	return (rstr);
}
