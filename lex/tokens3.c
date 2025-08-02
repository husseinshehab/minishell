/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 09:46:35 by ldarsa            #+#    #+#             */
/*   Updated: 2024/11/12 09:47:12 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	extract_cmd_helper(int *i, int j, t_type *type, char *str)
{
	char	*tracker;

	tracker = NULL;
	if (str[*i] == '\'')
	{
		tracker = extract_quotes1(str, i, j, type);
		if (tracker == NULL)
			return (1);
		free(tracker);
	}
	else if (str[*i] == '\"')
	{
		tracker = extract_quotes(str, i, j, type);
		if (tracker == NULL)
			return (1);
		free(tracker);
	}
	else
		(*i)++;
	return (0);
}

char	*extract_cmd(char *str, int *i, int j, t_type *type)
{
	char	*rstr;

	*type = WORD;
	(*i)++;
	while (str[*i] != '\0' && str[*i] != '|' && str[*i] != '>' && str[*i] != '<'
		&& str[*i] != ' ')
	{
		if (extract_cmd_helper(i, j, type, str))
			return (NULL);
	}
	rstr = trim_my_token(str, j, ((*i) - 1));
	return (rstr);
}
