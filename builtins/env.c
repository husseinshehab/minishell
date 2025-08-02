/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/02 22:03:37 by hshehab           #+#    #+#             */
/*   Updated: 2024/12/07 12:17:27 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_env(t_minishell *mini)
{
	t_env	*ptr;

	ptr = mini->env;
	while (ptr)
	{
		if (ft_strchr(ptr->string, '='))
		{
			if (!ptr->flag)
			{
				ptr = ptr->next;
				continue ;
			}
			if (ptr->flag)
				ft_printf("%s\n", ptr->string);
		}
		ptr = ptr->next;
	}
	return (0);
}
