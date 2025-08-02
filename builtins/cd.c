/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 16:16:39 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/07 18:05:38 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_cd(char **path, t_minishell *mini)
{
	struct stat	statbuf;
	char		cwd[BUFFER_SIZE];

	if (!path[1] || (path[1] && path[2]))
		return (1);
	if (!strcmp(path[1], "~"))
		return (go_to_home(mini));
	else if (!strcmp(path[1], "-"))
		return (go_to_last(mini));
	else if (!strcmp(path[1], "/"))
		return (go_to_slash(mini));
	else if (!strcmp(path[1], ".."))
		return (go_back(mini));
	if (stat(path[1], &statbuf) == -1)
		return (perror("cd"), 1);
	if (ft_cd_helper(statbuf, cwd, mini, path))
		return (1);
	return (0);
}
